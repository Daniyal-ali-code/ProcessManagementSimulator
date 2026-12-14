#include "MainWindow.h"
#include "GanttChart.h"
#include "ProcessTableModel.h"
#include "StateDiagram.h"
#include "Theme.h"

#include <QCheckBox>
#include <QBoxLayout>
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFile>
#include <QFileDialog>
#include <QFormLayout>
#include <QFrame>
#include <QGuiApplication>
#include <QGroupBox>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QKeySequence>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QRandomGenerator>
#include <QResizeEvent>
#include <QScrollArea>
#include <QScrollBar>
#include <QScreen>
#include <QSignalBlocker>
#include <QSpinBox>
#include <QStatusBar>
#include <QShortcut>
#include <QStringList>
#include <QTableView>
#include <QTableWidget>
#include <QTextStream>
#include <QTimer>
#include <QVBoxLayout>

// ------------------------------------------------------------------
// Small dialog used by "Create Process". It validates the input.
// ------------------------------------------------------------------
class ProcessDialog : public QDialog {
public:
    ProcessDialog(int defaultArrival, QWidget *parent) : QDialog(parent)
    {
        setWindowTitle("Create Process");
        auto *form = new QFormLayout(this);

        nameEdit = new QLineEdit("Process", this);
        nameEdit->setMaxLength(20);
        burst = new QSpinBox(this);       burst->setRange(1, 99);       burst->setValue(5);
        priority = new QSpinBox(this);    priority->setRange(1, 10);    priority->setValue(1);
        arrival = new QSpinBox(this);     arrival->setRange(0, 999);    arrival->setValue(defaultArrival);
        ioAfter = new QSpinBox(this);     ioAfter->setRange(0, 98);     ioAfter->setSpecialValueText("no I/O");
        ioDuration = new QSpinBox(this);  ioDuration->setRange(1, 20);  ioDuration->setValue(2);

        form->addRow("Process name", nameEdit);
        form->addRow("CPU burst time", burst);
        form->addRow("Priority (1 = highest)", priority);
        form->addRow("Arrival time", arrival);
        form->addRow("I/O request after (CPU units)", ioAfter);
        form->addRow("I/O duration (time units)", ioDuration);

        auto *box = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
        connect(box, &QDialogButtonBox::accepted, this, &ProcessDialog::accept);
        connect(box, &QDialogButtonBox::rejected, this, &ProcessDialog::reject);
        form->addRow(box);
    }

    void accept() override
    {
        if (nameEdit->text().trimmed().isEmpty()) {
            QMessageBox::warning(this, "Invalid input", "Please enter a process name.");
            return;
        }
        if (ioAfter->value() > 0 && ioAfter->value() >= burst->value()) {
            QMessageBox::warning(this, "Invalid input",
                                 "The I/O request must happen before the burst ends (I/O after < burst time).");
            return;
        }
        QDialog::accept();
    }

    QLineEdit *nameEdit;
    QSpinBox *burst, *priority, *arrival, *ioAfter, *ioDuration;
};

// ------------------------------------------------------------------
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), engine_(&pm_)
{
    setWindowTitle("Process Management Simulator");
    setMinimumSize(560, 500);
    if (QScreen *screen = QGuiApplication::primaryScreen()) {
        const QRect available = screen->availableGeometry();
        resize(qMin(1440, qMax(560, available.width() - 40)),
               qMin(900, qMax(500, available.height() - 60)));
    } else {
        resize(1280, 800);
    }
    scenarios_ = scenarioCatalog();

    model_ = new ProcessTableModel(&pm_, this);

    dashboardScroll_ = new QScrollArea(this);
    dashboardScroll_->setWidgetResizable(true);
    dashboardScroll_->setFrameShape(QFrame::NoFrame);
    auto *central = new QWidget(this);
    auto *root = new QVBoxLayout(central);
    root->setContentsMargins(12, 10, 12, 10);
    root->setSpacing(8);
    root->addWidget(buildHeader());
    root->addWidget(buildStatsStrip());

    bodyLayout_ = new QBoxLayout(QBoxLayout::LeftToRight);
    bodyLayout_->setSpacing(8);
    bottomControls_ = buildBottomControls();
    leftPanel_ = buildLeftPanel();
    centerPanel_ = buildCenter();
    rightPanel_ = buildRightPanel();
    bodyLayout_->addWidget(leftPanel_);
    bodyLayout_->addWidget(centerPanel_, 1);
    bodyLayout_->addWidget(rightPanel_);
    root->addLayout(bodyLayout_, 1);
    root->addWidget(bottomControls_);
    dashboardScroll_->setWidget(central);
    setCentralWidget(dashboardScroll_);
    scenarioTimer_ = new QTimer(this);
    connect(scenarioTimer_, &QTimer::timeout, this, &MainWindow::runNextScenarioStep);
    updateResponsiveLayout();

    connectSignals();
    applySpeed();
    onAlgorithmChanged();
    loadScenario(0);
    showStateExplanation(ProcessState::New);
    statusBar()->showMessage("Choose a guided case, or create your own process.");
    refreshUi();
}

// ---------------------------------------------------------------- UI building
QPushButton *MainWindow::makeButton(const QString &text, const QString &shortcut, const char *objectName)
{
    auto *b = new QPushButton(text);
    if (objectName) b->setObjectName(objectName);
    if (!shortcut.isEmpty()) {
        b->setShortcut(QKeySequence(shortcut));
        b->setToolTip("Shortcut: " + shortcut);
    }
    b->setCursor(Qt::PointingHandCursor);
    return b;
}

static QLabel *makeLabel(const QString &text, const char *objectName = nullptr)
{
    auto *l = new QLabel(text);
    if (objectName) l->setObjectName(objectName);
    return l;
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
    updateResponsiveLayout();
}

void MainWindow::showEvent(QShowEvent *event)
{
    QMainWindow::showEvent(event);
    QTimer::singleShot(0, this, [this]() { updateResponsiveLayout(); });
}

void MainWindow::updateResponsiveLayout()
{
    if (!dashboardScroll_ || !bodyLayout_ || !bottomLayout_ || !statsGrid_ || !processGrid_ || !table_)
        return;

    const int width = dashboardScroll_->viewport()->width();
    const bool wide = width >= 1120;
    headerLayout_->setDirection(width >= 900 ? QBoxLayout::LeftToRight : QBoxLayout::TopToBottom);
    headerMetricsLayout_->setDirection(width >= 760 ? QBoxLayout::LeftToRight : QBoxLayout::TopToBottom);
    bodyLayout_->setDirection(wide ? QBoxLayout::LeftToRight : QBoxLayout::TopToBottom);
    bottomLayout_->setDirection(wide ? QBoxLayout::LeftToRight : QBoxLayout::TopToBottom);
    leftPanel_->setMaximumWidth(wide ? 330 : QWIDGETSIZE_MAX);
    rightPanel_->setMaximumWidth(wide ? 278 : QWIDGETSIZE_MAX);

    const int stateColumns = width >= 1250 ? 7 : (width >= 760 ? 4 : (width >= 560 ? 3 : 2));
    for (QWidget *card : statCards_)
        statsGrid_->removeWidget(card);
    for (int i = 0; i < statCards_.size(); ++i)
        statsGrid_->addWidget(statCards_[i], i / stateColumns, i % stateColumns);
    for (int column = 0; column < 7; ++column)
        statsGrid_->setColumnStretch(column, column < stateColumns ? 1 : 0);

    const int controlColumns = 2;
    for (QPushButton *button : processButtons_)
        processGrid_->removeWidget(button);
    for (int i = 0; i < processButtons_.size(); ++i)
        processGrid_->addWidget(processButtons_[i], i / controlColumns, i % controlColumns);
    for (int column = 0; column < 2; ++column)
        processGrid_->setColumnStretch(column, 1);

    const bool compactTable = width < 900;
    for (int column = 0; column < table_->model()->columnCount(); ++column) {
        const bool guidedColumn = column == 0 || column == 2 || column == 8;
        const bool hideCompactColumn = compactTable
            && (column == 3 || column == 5 || column == 6 || column == 7);
        table_->setColumnHidden(column, scenarioMode_ ? !guidedColumn : hideCompactColumn);
    }
}

QWidget *MainWindow::buildHeader()
{
    auto *frame = new QFrame;
    frame->setObjectName("header");
    headerLayout_ = new QBoxLayout(QBoxLayout::LeftToRight, frame);
    headerLayout_->setContentsMargins(16, 8, 16, 8);
    headerLayout_->setSpacing(12);

    auto *titleWidget = new QWidget;
    auto *titles = new QVBoxLayout;
    titles->setSpacing(0);
    titles->addWidget(makeLabel("PROCESS STATE AND PROCESS MANAGEMENT SIMULATOR", "title"));
    titles->addWidget(makeLabel("Operating Systems Project | Seven-State Process Model", "subtitle"));
    titleWidget->setLayout(titles);

    auto *metricsWidget = new QWidget;
    headerMetricsLayout_ = new QBoxLayout(QBoxLayout::LeftToRight, metricsWidget);
    headerMetricsLayout_->setContentsMargins(0, 0, 0, 0);
    headerMetricsLayout_->setSpacing(10);
    demoBadge_ = makeLabel("DEMO MODE", "demoBadge");
    demoBadge_->hide();
    statusLabel_ = new QLabel;
    timeLabel_ = new QLabel;
    activeLabel_ = new QLabel;
    for (QLabel *l : {statusLabel_, timeLabel_, activeLabel_}) l->setStyleSheet("font-size:12px; font-weight:bold;");
    headerMetricsLayout_->addWidget(demoBadge_);
    headerMetricsLayout_->addWidget(statusLabel_);
    headerMetricsLayout_->addWidget(timeLabel_);
    headerMetricsLayout_->addWidget(activeLabel_);
    headerLayout_->addWidget(titleWidget, 1);
    headerLayout_->addWidget(metricsWidget);
    return frame;
}

QWidget *MainWindow::buildStatsStrip()
{
    auto *strip = new QWidget;
    statsGrid_ = new QGridLayout(strip);
    statsGrid_->setContentsMargins(0, 0, 0, 0);
    statsGrid_->setHorizontalSpacing(8);
    statsGrid_->setVerticalSpacing(6);
    static const char *titles[7] = {"NEW", "READY", "RUNNING", "WAITING",
                                    "READY SUSP.", "BLOCKED SUSP.", "TERMINATED"};
    static const char *colors[7] = {"#4C8DFF", "#A66CFF", "#1A9A5A", "#C77716",
                                    "#1593A3", "#B744A8", "#687386"};
    for (int i = 0; i < 7; ++i) {
        auto *card = new QFrame;
        card->setObjectName("card");
        auto *v = new QVBoxLayout(card);
        v->setContentsMargins(10, 5, 10, 5);
        v->setSpacing(0);
        v->addWidget(makeLabel(titles[i], "cardTitle"));
        statValues_[i] = makeLabel("0", "cardValue");
        statValues_[i]->setStyleSheet(QString("color:%1;").arg(colors[i]));
        v->addWidget(statValues_[i]);
        statCards_.append(card);
        statsGrid_->addWidget(card, 0, i);
    }
    statValues_[4]->setToolTip("Ready to run, but temporarily outside main memory");
    statValues_[5]->setToolTip("Waiting for an event while temporarily outside main memory");
    statValues_[6]->setToolTip("Includes processes killed by the user");
    return strip;
}

QWidget *MainWindow::buildLeftPanel()
{
    auto *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setMinimumWidth(0);
    scroll->setMaximumWidth(330);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    auto *content = new QWidget;
    auto *col = new QVBoxLayout(content);
    col->setContentsMargins(0, 0, 4, 0);
    col->setSpacing(5);

    scenarioGroup_ = new QGroupBox("Guided Cases");
    auto *caseLayout = new QVBoxLayout(scenarioGroup_);
    caseLayout->setContentsMargins(8, 12, 8, 8);
    caseLayout->setSpacing(5);
    scenarioList_ = new QListWidget;
    for (const ScenarioDefinition &scenario : scenarios_)
        scenarioList_->addItem(scenario.title);
    scenarioList_->setMinimumHeight(210);
    scenarioList_->setSelectionMode(QAbstractItemView::SingleSelection);
    caseLayout->addWidget(scenarioList_, 1);
    demoControlsGroup_ = new QGroupBox("Demonstration Controls");
    auto *demoGrid = new QGridLayout(demoControlsGroup_);
    demoGrid->setContentsMargins(8, 12, 8, 8);
    demoGrid->setHorizontalSpacing(5);
    demoGrid->setVerticalSpacing(5);
    scenarioNextButton_ = makeButton("Next Step");
    startButton_ = makeButton("Auto Run", "F5");
    pauseButton_ = makeButton("Pause", "F6");
    resumeButton_ = makeButton("Resume", "F7");
    stopDemoButton_ = makeButton("Stop");
    scenarioResetButton_ = makeButton("Reset Scenario");
    scenarioFullScreenButton_ = makeButton("Full Screen");
    scenarioFullScreenButton_->setToolTip("Show the selected case in presentation mode. Press F11 to exit.");
    manualModeButton_ = makeButton("Manual Mode");
    stepButton_ = makeButton("Step", "F9");
    demoButton_ = makeButton("Start Demo", "Ctrl+D", "demoButton");
    restartDemoButton_ = makeButton("Restart Demo");
    presentationButton_ = makeButton("Presentation Mode");
    presentationButton_->setCheckable(true);
    const QList<QPushButton *> demoButtons = {
        scenarioNextButton_, startButton_, pauseButton_, resumeButton_,
        stopDemoButton_, scenarioResetButton_, scenarioFullScreenButton_, manualModeButton_,
        stepButton_, demoButton_, restartDemoButton_, presentationButton_
    };
    for (int i = 0; i < demoButtons.size(); ++i)
        demoGrid->addWidget(demoButtons[i], i / 2, i % 2);
    demoGrid->setColumnStretch(0, 1);
    demoGrid->setColumnStretch(1, 1);
    col->addWidget(demoControlsGroup_);
    col->addWidget(procGroup_);
    col->addWidget(scenarioGroup_, 1);

    // Keep the configured scheduler available to the simulation code, but out of the teaching UI.
    schedGroup_ = new QGroupBox("Scheduler");
    auto *sl = new QFormLayout(schedGroup_);
    algoCombo_ = new QComboBox;
    algoCombo_->addItems({"FCFS", "SJF (non-preemptive)", "Round Robin"});
    quantumSpin_ = new QSpinBox;
    quantumSpin_->setRange(1, 20);
    quantumSpin_->setValue(2);
    sl->addRow("Algorithm", algoCombo_);
    sl->addRow("Time quantum", quantumSpin_);
    col->addWidget(schedGroup_);
    col->addStretch(0);
    scroll->setWidget(content);
    return scroll;
}

QWidget *MainWindow::buildCenter()
{
    auto *w = new QWidget;
    auto *col = new QVBoxLayout(w);
    col->setContentsMargins(0, 0, 0, 0);
    col->setSpacing(6);

    bannerLabel_ = new QLabel;
    bannerLabel_->setObjectName("banner");
    bannerLabel_->setWordWrap(true);
    bannerLabel_->setMinimumHeight(42);
    col->addWidget(bannerLabel_);

    diagram_ = new StateDiagram(&pm_);
    col->addWidget(diagram_, 6);

    auto *processGroup = new QGroupBox("Active Processes");
    activeProcessesGroup_ = processGroup;
    auto *processLayout = new QVBoxLayout(processGroup);
    processLayout->setContentsMargins(8, 12, 8, 8);
    table_ = new QTableView;
    table_->setModel(model_);
    table_->setSelectionBehavior(QAbstractItemView::SelectRows);
    table_->setSelectionMode(QAbstractItemView::SingleSelection);
    table_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table_->verticalHeader()->setVisible(false);
    table_->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table_->setMinimumHeight(125);
    processLayout->addWidget(table_);
    col->addWidget(processGroup, 2);

    auto *queues = new QFrame;
    queues->setObjectName("queueStrip");
    auto *queueLayout = new QHBoxLayout(queues);
    queueLayout->setContentsMargins(10, 5, 10, 5);
    cpuStatusLabel_ = makeLabel("CPU: Idle");
    readyQueueLabel_ = makeLabel("Ready Queue: empty");
    waitingQueueLabel_ = makeLabel("Waiting Queue: empty");
    for (QLabel *label : {cpuStatusLabel_, readyQueueLabel_, waitingQueueLabel_}) {
        label->setWordWrap(true);
        queueLayout->addWidget(label, 1);
    }
    col->addWidget(queues);

    gantt_ = new GanttChart(&engine_);
    ganttScroll_ = new QScrollArea;
    ganttScroll_->setWidget(gantt_);
    ganttScroll_->setWidgetResizable(false);
    ganttScroll_->setFixedHeight(100);
    col->addWidget(ganttScroll_);
    return w;
}

QWidget *MainWindow::buildRightPanel()
{
    auto *w = new QWidget;
    w->setMinimumWidth(0);
    w->setMaximumWidth(278);
    auto *col = new QVBoxLayout(w);
    col->setContentsMargins(0, 0, 0, 0);
    col->setSpacing(8);

    eduGroup_ = new QGroupBox("Explanation");
    auto *el = new QVBoxLayout(eduGroup_);
    el->setContentsMargins(10, 14, 10, 10);
    el->setSpacing(7);
    scenarioDescriptionLabel_ = makeLabel("");
    scenarioDescriptionLabel_->setWordWrap(true);
    scenarioProgressLabel_ = makeLabel("");
    scenarioStateLabel_ = makeLabel("");
    scenarioNextLabel_ = makeLabel("");
    scenarioNextLabel_->setWordWrap(true);
    scenarioReasonLabel_ = makeLabel("");
    scenarioReasonLabel_->setWordWrap(true);
    el->addWidget(scenarioDescriptionLabel_);
    el->addWidget(scenarioProgressLabel_);
    el->addWidget(scenarioStateLabel_);
    el->addWidget(scenarioNextLabel_);
    el->addWidget(scenarioReasonLabel_);

    eduLabel_ = new QLabel;
    eduLabel_->setWordWrap(true);
    eduLabel_->setTextFormat(Qt::RichText);
    el->addWidget(eduLabel_);
    eduCheck_ = new QCheckBox("Show state explanation");
    eduCheck_->setChecked(true);
    el->addWidget(eduCheck_);
    col->addWidget(eduGroup_);

    activityLogGroup_ = new QGroupBox("Transition History");
    auto *logLayout = new QVBoxLayout(activityLogGroup_);
    logLayout->setContentsMargins(8, 12, 8, 8);
    logView_ = new QPlainTextEdit;
    logView_->setReadOnly(true);
    logView_->setMaximumBlockCount(5000);
    logView_->setMinimumHeight(130);
    logLayout->addWidget(logView_);
    auto *logButtonRow = new QHBoxLayout;
    clearLogButton_ = makeButton("Clear", "Ctrl+L");
    exportLogButton_ = makeButton("Export...", "Ctrl+E");
    logButtonRow->addWidget(clearLogButton_);
    logButtonRow->addWidget(exportLogButton_);
    speedCombo_ = new QComboBox;
    speedCombo_->addItems({"Slow", "Normal", "Fast"});
    speedCombo_->setCurrentIndex(0);
    speedCombo_->setMaximumWidth(105);
    logButtonRow->addWidget(new QLabel("Speed"));
    logButtonRow->addWidget(speedCombo_);
    logLayout->addLayout(logButtonRow);
    col->addWidget(activityLogGroup_);
    col->addStretch(1);
    return w;
}

QWidget *MainWindow::buildBottomControls()
{
    auto *bar = new QWidget;
    bottomLayout_ = new QBoxLayout(QBoxLayout::LeftToRight, bar);
    bottomLayout_->setContentsMargins(0, 0, 0, 0);
    bottomLayout_->setSpacing(8);

    procGroup_ = new QGroupBox("Process Management");
    processGrid_ = new QGridLayout(procGroup_);
    processGrid_->setContentsMargins(8, 13, 8, 7);
    processGrid_->setHorizontalSpacing(5);
    processGrid_->setVerticalSpacing(5);

    createButton_ = makeButton("Create Process", "Ctrl+N");
    musicPlayerButton_ = makeButton("Add Music Player");
    sampleButton_ = makeButton("Add 5 Sample Processes");
    musicPlayerButton_->setToolTip("Add a Music Player process that requests I/O during execution.");
    admitButton_ = makeButton("Admit to Ready");
    scheduleButton_ = makeButton("Allocate CPU", "F8");
    blockButton_ = makeButton("Request I/O", "Ctrl+B");
    unblockButton_ = makeButton("Complete I/O", "Ctrl+U");
    interruptButton_ = makeButton("Interrupt Process");
    terminateButton_ = makeButton("Terminate", "Del", "dangerButton");
    resetButton_ = makeButton("Reset", "Ctrl+R");
    processButtons_ = {
        createButton_, admitButton_, scheduleButton_, blockButton_, unblockButton_,
        interruptButton_, terminateButton_, resetButton_, musicPlayerButton_, sampleButton_
    };
    for (int i = 0; i < processButtons_.size(); ++i)
        processGrid_->addWidget(processButtons_[i], 0, i);
    for (int column = 0; column < processButtons_.size(); ++column)
        processGrid_->setColumnStretch(column, 1);
    suspendGroup_ = new QGroupBox("Suspension Controls");
    suspendGrid_ = new QGridLayout(suspendGroup_);
    suspendGrid_->setContentsMargins(8, 13, 8, 7);
    suspendGrid_->setHorizontalSpacing(5);
    suspendGrid_->setVerticalSpacing(5);
    suspendButton_ = makeButton("Suspend Ready");
    resumeSuspendedButton_ = makeButton("Resume Ready");
    suspendWaitingButton_ = makeButton("Suspend Waiting");
    completeSuspendedIoButton_ = makeButton("Complete Suspended I/O");
    resumeBlockedButton_ = makeButton("Resume Blocked");
    suspendButton_->setToolTip("Move a selected READY process out of main memory.");
    suspendWaitingButton_->setToolTip("Move a selected WAITING process out of main memory.");
    resumeSuspendedButton_->setToolTip("Return a READY SUSPENDED process to the Ready Queue.");
    completeSuspendedIoButton_->setToolTip("Complete I/O while the process remains suspended.");
    resumeBlockedButton_->setToolTip("Return a BLOCKED SUSPENDED process to WAITING.");
    const QList<QPushButton *> suspendButtons = {
        suspendButton_, resumeSuspendedButton_, suspendWaitingButton_,
        completeSuspendedIoButton_, resumeBlockedButton_
    };
    for (int i = 0; i < suspendButtons.size(); ++i)
        suspendGrid_->addWidget(suspendButtons[i], i / 2, i % 2);
    suspendGrid_->setColumnStretch(0, 1);
    suspendGrid_->setColumnStretch(1, 1);
    bottomLayout_->addWidget(suspendGroup_, 2);

    return bar;
}

void MainWindow::connectSignals()
{
    connect(createButton_, &QPushButton::clicked, this, &MainWindow::createProcessDialog);
    connect(musicPlayerButton_, &QPushButton::clicked, this, &MainWindow::addMusicPlayerProcess);
    connect(sampleButton_, &QPushButton::clicked, this, &MainWindow::addSampleProcesses);
    connect(admitButton_, &QPushButton::clicked, this, &MainWindow::admitProcess);
    connect(startButton_, &QPushButton::clicked, this, &MainWindow::startSimulation);
    connect(pauseButton_, &QPushButton::clicked, this, &MainWindow::pauseSimulation);
    connect(resumeButton_, &QPushButton::clicked, this, &MainWindow::resumeSimulation);
    connect(stepButton_, &QPushButton::clicked, this, &MainWindow::stepOnce);
    connect(scheduleButton_, &QPushButton::clicked, this, &MainWindow::scheduleNext);
    connect(interruptButton_, &QPushButton::clicked, this, &MainWindow::interruptProcess);
    connect(blockButton_, &QPushButton::clicked, this, &MainWindow::blockProcess);
    connect(unblockButton_, &QPushButton::clicked, this, &MainWindow::unblockProcess);
    connect(suspendButton_, &QPushButton::clicked, this, &MainWindow::suspendProcess);
    connect(suspendWaitingButton_, &QPushButton::clicked, this, &MainWindow::suspendWaitingProcess);
    connect(resumeSuspendedButton_, &QPushButton::clicked, this, &MainWindow::resumeSuspendedProcess);
    connect(completeSuspendedIoButton_, &QPushButton::clicked, this, &MainWindow::completeSuspendedIo);
    connect(resumeBlockedButton_, &QPushButton::clicked, this, &MainWindow::resumeBlockedProcess);
    connect(terminateButton_, &QPushButton::clicked, this, &MainWindow::terminateProcess);
    connect(resetButton_, &QPushButton::clicked, this, &MainWindow::resetSimulation);
    connect(demoButton_, &QPushButton::clicked, this, &MainWindow::startDemo);
    connect(stopDemoButton_, &QPushButton::clicked, this, &MainWindow::stopDemo);
    connect(restartDemoButton_, &QPushButton::clicked, this, &MainWindow::restartDemo);
    connect(presentationButton_, &QPushButton::toggled, this, &MainWindow::togglePresentation);
    connect(clearLogButton_, &QPushButton::clicked, this, &MainWindow::clearLog);
    connect(exportLogButton_, &QPushButton::clicked, this, &MainWindow::exportLog);
    connect(scenarioList_, &QListWidget::currentRowChanged, this, &MainWindow::loadScenario);
    connect(scenarioNextButton_, &QPushButton::clicked, this, &MainWindow::runNextScenarioStep);
    connect(scenarioResetButton_, &QPushButton::clicked, this, &MainWindow::resetScenario);
    connect(scenarioFullScreenButton_, &QPushButton::clicked, this, &MainWindow::viewScenarioFullScreen);
    connect(manualModeButton_, &QPushButton::clicked, this, &MainWindow::openManualMode);
    auto *presentationShortcut = new QShortcut(QKeySequence(Qt::Key_F11), this);
    connect(presentationShortcut, &QShortcut::activated, this, [this]() {
        presentationButton_->setChecked(!presentation_);
    });
    connect(algoCombo_, &QComboBox::currentIndexChanged, this, &MainWindow::onAlgorithmChanged);
    connect(quantumSpin_, &QSpinBox::valueChanged, this, &MainWindow::onAlgorithmChanged);
    connect(speedCombo_, &QComboBox::currentIndexChanged, this, &MainWindow::applySpeed);
    connect(eduCheck_, &QCheckBox::toggled, this, [this](bool on) { eduLabel_->setVisible(on); });

    // The simulation is the single source of truth: everything below only REACTS to it.
    connect(&pm_, &ProcessManager::stateChanged, this, &MainWindow::onStateChanged);
    connect(&pm_, &ProcessManager::eventLogged, this, &MainWindow::onEventLogged);
    connect(&pm_, &ProcessManager::operationRejected, this,
            [this](const QString &text) { statusBar()->showMessage("Not allowed: " + text, 6000); });
    connect(&pm_, &ProcessManager::dataChanged, this, &MainWindow::refreshUi);
    connect(&pm_, &ProcessManager::processCreated, this, [this](int pid) {
        const int keep = selectedPid_;
        reloading_ = true;
        model_->reload();
        reloading_ = false;
        if (keep != -1) selectPid(keep);
        const Process *p = pm_.find(pid);
        if (p) setBanner(QString("%1: %2 has been created and is in the NEW state.").arg(p->label(), p->name),
                         stateExplanation(ProcessState::New));
    });
    connect(&pm_, &ProcessManager::managerReset, this, [this]() {
        selectedPid_ = -1;
        reloading_ = true;
        model_->reload();
        reloading_ = false;
    });
    connect(&engine_, &SimulationEngine::ticked, this, &MainWindow::refreshUi);
    connect(&engine_, &SimulationEngine::runStateChanged, this, &MainWindow::refreshUi);
    connect(&engine_, &SimulationEngine::simulationFinished, this, [this]() {
        setBanner("All processes have finished or been terminated. The simulation is complete.",
                  "Press Reset, create new processes, or restart the demo.");
    });

    connect(table_->selectionModel(), &QItemSelectionModel::selectionChanged, this, &MainWindow::onSelectionChanged);
    connect(diagram_, &StateDiagram::processClicked, this, &MainWindow::selectPid);
    connect(diagram_, &StateDiagram::stateClicked, this, &MainWindow::showStateExplanation);
}

// ------------------------------------------------------------ process creation
void MainWindow::createProcessDialog()
{
    ProcessDialog dlg(pm_.clock(), this);
    if (dlg.exec() != QDialog::Accepted) return;
    leaveGuidedMode();
    pm_.createProcess(dlg.nameEdit->text().trimmed(), dlg.burst->value(), dlg.priority->value(),
                      dlg.arrival->value(), dlg.ioAfter->value(), dlg.ioDuration->value());
}

void MainWindow::addMusicPlayerProcess()
{
    leaveGuidedMode();
    const int pid = pm_.createProcess("Music Player", 6, 1, pm_.clock(), 3, 2);
    statusBar()->showMessage(QString("Added P%1 with a disk I/O request after 3 CPU units.").arg(pid), 5000);
}

void MainWindow::loadScenario(int index)
{
    if (index < 0 || index >= scenarios_.size()) return;

    if (!scenarioMode_ && !pm_.processes().isEmpty()) {
        const auto answer = QMessageBox::question(
            this, "Load guided case",
            "Loading a case replaces the current process list. Continue?");
        if (answer != QMessageBox::Yes) {
            const QSignalBlocker blocker(scenarioList_);
            scenarioList_->setCurrentRow(currentScenarioIndex_);
            return;
        }
    }

    scenarioTimer_->stop();
    scenarioAutoPaused_ = false;
    {
        const QSignalBlocker blocker(scenarioList_);
        scenarioList_->setCurrentRow(index);
    }

    engine_.reset();
    logView_->clear();
    demoMode_ = false;
    scenarioMode_ = true;
    currentScenarioIndex_ = index;
    scenarioStepIndex_ = 0;
    scenarioLastProcessNumber_ = 1;
    scenarioPids_.clear();

    const ScenarioDefinition &scenario = scenarios_[index];
    int algorithmIndex = 0;
    if (scenario.algorithm == SchedulingAlgorithm::SJF) algorithmIndex = 1;
    if (scenario.algorithm == SchedulingAlgorithm::RoundRobin) algorithmIndex = 2;
    {
        const QSignalBlocker algorithmBlocker(algoCombo_);
        const QSignalBlocker quantumBlocker(quantumSpin_);
        algoCombo_->setCurrentIndex(algorithmIndex);
        quantumSpin_->setValue(scenario.quantum);
    }
    engine_.scheduler().setAlgorithm(scenario.algorithm);
    engine_.scheduler().setTimeQuantum(scenario.quantum);

    for (const ScenarioProcess &process : scenario.processes) {
        const int pid = pm_.createProcess(process.name, process.burstTime, 1, 0,
                                          process.ioAfter, process.ioDuration);
        scenarioPids_.append(pid);
    }

    updateScenarioPanel();
    setBanner(scenario.title, scenario.description);
    updateModeVisibility();
    statusBar()->showMessage("Guided case loaded. Read the expected transition, then run one step.");
    refreshUi();
}

void MainWindow::resetScenario()
{
    const int index = currentScenarioIndex_;
    if (index >= 0) {
        scenarioMode_ = true;
        loadScenario(index);
    }
}

void MainWindow::viewScenarioFullScreen()
{
    if (presentation_) {
        presentationButton_->setChecked(false);
        return;
    }
    if (!scenarioMode_) {
        statusBar()->showMessage("Select a guided case before opening its full-screen demonstration.", 5000);
        return;
    }
    presentationButton_->setChecked(true);
}

void MainWindow::openManualMode()
{
    leaveGuidedMode();
}

QString MainWindow::scenarioActionText(const ScenarioStep &step) const
{
    const QString processName = QString("P%1").arg(step.processNumber);
    switch (step.action) {
    case ScenarioAction::Admit:
        return processName + " enters the Ready Queue";
    case ScenarioAction::Schedule:
        return "Run the scheduler and dispatch the next Ready process";
    case ScenarioAction::Tick:
        return "Advance the simulation by one time unit";
    case ScenarioAction::Block:
        return processName + " waits for an event";
    case ScenarioAction::Unblock:
        return "Finish the waiting event for " + processName;
    case ScenarioAction::Suspend:
        return "Suspend " + processName;
    case ScenarioAction::Resume:
        return "Resume " + processName;
    case ScenarioAction::Terminate:
        return "Terminate " + processName;
    }
    return "Unknown case step";
}

void MainWindow::runNextScenarioStep()
{
    if (!scenarioMode_ || currentScenarioIndex_ < 0) return;
    if (engine_.runState() == SimulationEngine::RunState::Running) {
        statusBar()->showMessage("Pause the automatic simulation before stepping through a case.", 5000);
        return;
    }

    const ScenarioDefinition &scenario = scenarios_[currentScenarioIndex_];
    if (scenarioStepIndex_ >= scenario.steps.size()) {
        updateScenarioPanel();
        return;
    }

    const ScenarioStep &step = scenario.steps[scenarioStepIndex_];
    int pid = -1;
    if (step.processNumber > 0 && step.processNumber <= scenarioPids_.size()) {
        pid = scenarioPids_[step.processNumber - 1];
        scenarioLastProcessNumber_ = step.processNumber;
        selectPid(pid);
    }

    if (!executeScenarioStep(step, pid, pm_, engine_)) {
        scenarioTimer_->stop();
        scenarioAutoPaused_ = false;
        updateButtons();
        return;
    }

    ++scenarioStepIndex_;
    if (scenarioStepIndex_ >= scenario.steps.size()) {
        scenarioTimer_->stop();
        scenarioAutoPaused_ = false;
        if (pm_.allFinished()) {
            setBanner("Guided case complete. Every process reached TERMINATED.",
                      "Reset the scenario to demonstrate it again.");
        } else {
            pm_.reject("This guided case ended before every process reached TERMINATED.");
        }
    }
    updateScenarioPanel();
    updateButtons();
}

void MainWindow::updateScenarioPanel()
{
    if (!scenarioDescriptionLabel_) return;

    if (!scenarioMode_ || currentScenarioIndex_ < 0) {
        scenarioDescriptionLabel_->setText("Select a guided case to see its purpose and expected process-state changes.");
        scenarioProgressLabel_->setText("No guided case is loaded.");
        scenarioStateLabel_->setText("Current process state: -");
        scenarioNextLabel_->setText("Choose a case to begin.");
        scenarioReasonLabel_->clear();
        return;
    }

    const ScenarioDefinition &scenario = scenarios_[currentScenarioIndex_];
    scenarioDescriptionLabel_->setText(scenario.description);

    const int stepCount = scenario.steps.size();
    if (scenarioStepIndex_ >= stepCount) {
        if (pm_.allFinished()) {
            scenarioProgressLabel_->setText(QString("Case complete: %1 steps.").arg(stepCount));
            scenarioNextLabel_->setText("All processes reached TERMINATED. Reset Scenario to replay it.");
            scenarioReasonLabel_->clear();
        } else {
            scenarioProgressLabel_->setText("Case steps ended before all processes terminated.");
            scenarioNextLabel_->setText("Reset Scenario and replay this case.");
            scenarioReasonLabel_->setText("At least one process is still active; the case is not complete.");
        }
    } else {
        const ScenarioStep &step = scenario.steps[scenarioStepIndex_];
        scenarioProgressLabel_->setText(QString("Next step: %1 of %2")
                                            .arg(scenarioStepIndex_ + 1).arg(stepCount));
        scenarioNextLabel_->setText(
            QString("Next: %1\nExpected: %2")
                .arg(scenarioActionText(step), step.expectedTransition));
        scenarioReasonLabel_->setText("Why: " + step.reason);
    }

    if (scenarioLastProcessNumber_ > 0 && scenarioLastProcessNumber_ <= scenarioPids_.size()) {
        const Process *process = pm_.find(scenarioPids_[scenarioLastProcessNumber_ - 1]);
        if (process) {
            scenarioStateLabel_->setText(
                QString("Current process: %1 - %2")
                    .arg(process->label(), stateToString(process->state)));
            return;
        }
    }
    scenarioStateLabel_->setText("Current process state: -");
}

void MainWindow::leaveGuidedMode()
{
    if (!scenarioMode_) return;
    scenarioTimer_->stop();
    scenarioAutoPaused_ = false;
    scenarioMode_ = false;
    updateModeVisibility();
    updateScenarioPanel();
    updateButtons();
    statusBar()->showMessage("Manual simulation mode. Select a case to start a guided demonstration.", 5000);
}

void MainWindow::updateQueueSummary()
{
    if (!cpuStatusLabel_ || !readyQueueLabel_ || !waitingQueueLabel_) return;

    const int runningPid = pm_.runningPid();
    if (runningPid == -1) {
        cpuStatusLabel_->setText("CPU: Idle");
    } else {
        const Process *running = pm_.find(runningPid);
        cpuStatusLabel_->setText("CPU: " + (running ? running->label() : QString("Busy")));
    }

    QStringList readyProcesses;
    for (int pid : pm_.readyQueue()) {
        const Process *process = pm_.find(pid);
        if (process) readyProcesses.append(process->label());
    }
    readyQueueLabel_->setText("Ready Queue: "
                              + (readyProcesses.isEmpty() ? QString("empty") : readyProcesses.join(", ")));

    QStringList waitingProcesses;
    for (const Process &process : pm_.processes()) {
        if (process.state == ProcessState::Waiting)
            waitingProcesses.append(process.label());
        else if (process.state == ProcessState::SuspendedWaiting)
            waitingProcesses.append(process.label() + " (suspended)");
    }
    waitingQueueLabel_->setText("Waiting Queue: "
                                + (waitingProcesses.isEmpty() ? QString("empty")
                                                              : waitingProcesses.join(", ")));
}

void MainWindow::addSampleProcesses()
{
    leaveGuidedMode();
    static const char *names[] = {"Music Player", "Browser", "Text Editor", "File Manager",
                                  "Terminal", "Database", "Backup", "Photo Viewer"};
    QRandomGenerator *rng = QRandomGenerator::global();
    for (int i = 0; i < 5; ++i) {
        const int burst = rng->bounded(2, 10);
        const int priority = rng->bounded(1, 6);
        const int arrival = pm_.clock() + rng->bounded(0, 5);
        int ioAfter = 0;
        if (burst >= 4 && rng->bounded(0, 3) == 0) ioAfter = rng->bounded(1, burst);  // 1 .. burst-1
        pm_.createProcess(names[sampleCounter_++ % 8], burst, priority, arrival, ioAfter, 2);
    }
}

// ----------------------------------------------------------- simulation controls
void MainWindow::startSimulation()
{
    if (pm_.processes().isEmpty()) {
        QMessageBox::information(this, "No processes", "Create at least one process first (or press START DEMO).");
        return;
    }
    if (pm_.allFinished()) {
        QMessageBox::information(this, "Finished", "All processes are terminated. Reset or create new processes.");
        return;
    }
    if (scenarioMode_) {
        scenarioAutoPaused_ = false;
        scenarioTimer_->start();
        statusBar()->showMessage("Auto Run is stepping through this case until every process is TERMINATED.");
        updateButtons();
        return;
    }
    leaveGuidedMode();
    applySpeed();
    engine_.start();
}

void MainWindow::pauseSimulation()
{
    if (scenarioTimer_->isActive()) {
        scenarioTimer_->stop();
        scenarioAutoPaused_ = true;
        updateButtons();
        return;
    }
    engine_.pause();
}

void MainWindow::resumeSimulation()
{
    if (scenarioAutoPaused_ && scenarioMode_) {
        scenarioAutoPaused_ = false;
        scenarioTimer_->start();
        updateButtons();
        return;
    }
    engine_.resume();
}

void MainWindow::stepOnce()
{
    if (engine_.runState() == SimulationEngine::RunState::Running) return;
    if (pm_.processes().isEmpty() || pm_.allFinished()) {
        statusBar()->showMessage("Nothing to simulate: create processes first.", 4000);
        return;
    }
    if (scenarioMode_) {
        runNextScenarioStep();
        return;
    }
    leaveGuidedMode();
    engine_.tick();
}

void MainWindow::scheduleNext()
{
    if (engine_.runState() == SimulationEngine::RunState::Running) return;  // automatic mode does it
    leaveGuidedMode();
    engine_.scheduleNext();
}

void MainWindow::admitProcess()
{
    leaveGuidedMode();
    int pid = -1;
    const Process *selected = selectedPid_ == -1 ? nullptr : pm_.find(selectedPid_);
    if (selected && selected->state == ProcessState::New && selected->arrivalTime <= pm_.clock())
        pid = selected->pid;
    if (pid == -1) {
        for (const Process &process : pm_.processes()) {
            if (process.state == ProcessState::New && process.arrivalTime <= pm_.clock()) {
                pid = process.pid;
                break;
            }
        }
    }
    if (pid == -1) {
        pm_.reject("No NEW process has arrived and is ready to be admitted.");
        return;
    }
    pm_.admit(pid);
}

void MainWindow::interruptProcess()
{
    leaveGuidedMode();
    if (pm_.runningPid() == -1) {
        pm_.reject("No process is RUNNING, so there is nothing to interrupt.");
        return;
    }
    pm_.preempt("interrupted by the user");
}

void MainWindow::blockProcess()
{
    leaveGuidedMode();
    const int pid = pm_.runningPid();
    if (pid == -1) {
        pm_.reject("No process is RUNNING, so there is nothing to block.");
        return;
    }
    pm_.block(pid, -1, "blocked by the user - press Unblock to wake it");
}

void MainWindow::unblockProcess()
{
    leaveGuidedMode();
    int pid = -1;
    const Process *sel = selectedPid_ != -1 ? pm_.find(selectedPid_) : nullptr;
    if (sel && (sel->state == ProcessState::Waiting || sel->state == ProcessState::SuspendedWaiting)) {
        pid = sel->pid;
    } else {
        for (const Process &p : pm_.processes())
            if (p.state == ProcessState::Waiting || p.state == ProcessState::SuspendedWaiting) {
                pid = p.pid;
                break;
            }
    }
    if (pid == -1) {
        pm_.reject("No process is WAITING or BLOCKED SUSPENDED.");
        return;
    }
    pm_.unblock(pid, "unblocked by the user");
}

void MainWindow::suspendProcess()
{
    leaveGuidedMode();
    const Process *selected = selectedPid_ == -1 ? nullptr : pm_.find(selectedPid_);
    if (!selected || selected->state != ProcessState::Ready) {
        pm_.reject("Select a READY process before suspending it.");
        return;
    }
    pm_.suspend(selectedPid_);
}

void MainWindow::suspendWaitingProcess()
{
    leaveGuidedMode();
    const Process *selected = selectedPid_ == -1 ? nullptr : pm_.find(selectedPid_);
    if (!selected || selected->state != ProcessState::Waiting) {
        pm_.reject("Select a WAITING process before suspending it.");
        return;
    }
    pm_.suspend(selectedPid_);
}

void MainWindow::resumeSuspendedProcess()
{
    leaveGuidedMode();
    const Process *selected = selectedPid_ == -1 ? nullptr : pm_.find(selectedPid_);
    if (!selected || selected->state != ProcessState::SuspendedReady) {
        pm_.reject("Select a READY SUSPENDED process before resuming it.");
        return;
    }
    pm_.resumeSuspended(selectedPid_);
}

void MainWindow::completeSuspendedIo()
{
    leaveGuidedMode();
    const Process *selected = selectedPid_ == -1 ? nullptr : pm_.find(selectedPid_);
    if (!selected || selected->state != ProcessState::SuspendedWaiting) {
        pm_.reject("Select a BLOCKED SUSPENDED process before completing its I/O.");
        return;
    }
    pm_.unblock(selectedPid_, "I/O completed while suspended");
}

void MainWindow::resumeBlockedProcess()
{
    leaveGuidedMode();
    const Process *selected = selectedPid_ == -1 ? nullptr : pm_.find(selectedPid_);
    if (!selected || selected->state != ProcessState::SuspendedWaiting) {
        pm_.reject("Select a BLOCKED SUSPENDED process before resuming it.");
        return;
    }
    pm_.resumeSuspended(selectedPid_);
}

void MainWindow::terminateProcess()
{
    leaveGuidedMode();

    // Prefer the selected live process. A stale selection (for example, a row
    // that is already TERMINATED) must not prevent terminating the running one.
    const Process *selected = selectedPid_ == -1 ? nullptr : pm_.find(selectedPid_);
    int pid = (selected && selected->state != ProcessState::Terminated)
        ? selected->pid : pm_.runningPid();

    if (pid == -1) {
        pm_.reject("Select a live process in the table (or click its token) first.");
        return;
    }

    pm_.terminate(pid);
}

void MainWindow::resetSimulation()
{
    scenarioTimer_->stop();
    scenarioAutoPaused_ = false;
    demoMode_ = false;
    scenarioMode_ = false;
    currentScenarioIndex_ = -1;
    scenarioPids_.clear();
    scenarioStepIndex_ = 0;
    {
        const QSignalBlocker blocker(scenarioList_);
        scenarioList_->setCurrentRow(-1);
    }
    engine_.reset();
    logView_->clear();
    setBanner("Simulation reset. Create processes or press START DEMO.", QString());
    updateModeVisibility();
    updateScenarioPanel();
    updateButtons();
}

// ---------------------------------------------------------------- demo mode
// Five fixed processes: the same values every time, so a demo is predictable.
void MainWindow::loadDemoProcesses()
{
    resetSimulation();
    algoCombo_->setCurrentIndex(2);       // Round Robin
    quantumSpin_->setValue(2);
    onAlgorithmChanged();

    struct Demo { const char *name; int burst, priority, arrival, ioAfter, ioDuration; };
    static const Demo demo[] = {
        {"Browser",       6, 2, 0, 3, 2},   // asks for I/O after 3 CPU units
        {"Music Player",  4, 1, 1, 0, 0},
        {"Text Editor",   8, 3, 2, 4, 3},   // asks for I/O after 4 CPU units
        {"File Manager",  3, 2, 3, 0, 0},
        {"Media Player",  5, 1, 4, 0, 0},
    };
    for (const Demo &d : demo)
        pm_.createProcess(d.name, d.burst, d.priority, d.arrival, d.ioAfter, d.ioDuration);
    demoMode_ = true;
}

void MainWindow::startDemo()
{
    if (!demoMode_ && !pm_.processes().isEmpty()) {
        const auto answer = QMessageBox::question(this, "Start demo",
            "Starting the demo will reset the current simulation. Continue?");
        if (answer != QMessageBox::Yes) return;
    }
    loadDemoProcesses();
    setBanner("DEMO: five processes were created (all NEW). The simulation starts now.", QString());
    applySpeed();
    engine_.start();
    updateButtons();
}

void MainWindow::stopDemo()
{
    if (scenarioTimer_->isActive()) {
        scenarioTimer_->stop();
        scenarioAutoPaused_ = true;
    } else {
        engine_.pause();
    }
    setBanner("Simulation stopped. Processes remain at their current states.",
              "Use Resume or Next Step to continue, or Reset Scenario to start over.");
    updateButtons();
}

void MainWindow::restartDemo() { startDemo(); }

void MainWindow::togglePresentation(bool on)
{
    presentation_ = on;
    presentationButton_->setText(on ? "Exit Full Screen (F11)" : "Presentation Mode");
    scenarioFullScreenButton_->setText(on ? "Exit Full Screen" : "Full Screen");
    updateModeVisibility();
    diagram_->setPresentationMode(on);
    bannerLabel_->setStyleSheet(on ? "font-size:22px;" : "font-size:13px;");
    table_->setStyleSheet(on ? "font-size:16px;" : "");
    bannerLabel_->setMinimumHeight(on ? 90 : 54);
    if (on) showFullScreen(); else showNormal();
    applySpeed();                        // presentation animations are slower
}

void MainWindow::updateModeVisibility()
{
    schedGroup_->hide();
    bottomControls_->setVisible(!presentation_);
    rightPanel_->setVisible(true);
    activityLogGroup_->setVisible(true);
    scenarioNextButton_->setVisible(scenarioMode_);
    scenarioResetButton_->setVisible(scenarioMode_);
    scenarioFullScreenButton_->setVisible(scenarioMode_);
    manualModeButton_->setVisible(scenarioMode_);
    stepButton_->setVisible(!scenarioMode_);
    demoButton_->setVisible(!scenarioMode_);
    restartDemoButton_->setVisible(!scenarioMode_);
    stopDemoButton_->setVisible(scenarioMode_ || demoMode_);
    presentationButton_->setVisible(!scenarioMode_);
    ganttScroll_->setVisible(!scenarioMode_ && !presentation_);
    activeProcessesGroup_->setTitle(scenarioMode_ ? "Active Processes" : "Process Control Block (PCB)");
    updateResponsiveLayout();
}

// ------------------------------------------------------------------ extras
void MainWindow::showComparison()
{
    if (pm_.processes().isEmpty()) {
        QMessageBox::information(this, "No processes", "Create processes (or run the demo) first.");
        return;
    }
    const QVector<ComparisonResult> results = compareAlgorithms(pm_.processes(), quantumSpin_->value());

    QDialog dlg(this);
    dlg.setWindowTitle("Scheduling comparison");
    dlg.resize(760, 300);
    auto *col = new QVBoxLayout(&dlg);
    col->addWidget(new QLabel(QString("Same workload (original burst/arrival times), Round Robin quantum = %1.")
                                  .arg(quantumSpin_->value())));
    auto *t = new QTableWidget(static_cast<int>(results.size()), 6, &dlg);
    t->setHorizontalHeaderLabels({"Algorithm", "Avg waiting time", "Avg turnaround", "Total time",
                                  "CPU utilization %", "Dispatches"});
    t->setEditTriggers(QAbstractItemView::NoEditTriggers);
    t->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    t->verticalHeader()->setVisible(false);
    double best = results.first().avgWaiting;
    for (const ComparisonResult &r : results) best = qMin(best, r.avgWaiting);
    for (int i = 0; i < results.size(); ++i) {
        const ComparisonResult &r = results[i];
        const QStringList cells = {r.algorithm, QString::number(r.avgWaiting, 'f', 2),
                                   QString::number(r.avgTurnaround, 'f', 2), QString::number(r.totalTime),
                                   QString::number(r.utilization, 'f', 1), QString::number(r.contextSwitches)};
        for (int c = 0; c < 6; ++c) {
            auto *item = new QTableWidgetItem(cells[c]);
            item->setTextAlignment(Qt::AlignCenter);
            if (r.avgWaiting == best) item->setBackground(QColor(61, 220, 132, 70));
            t->setItem(i, c, item);
        }
    }
    col->addWidget(t);
    auto *note = new QLabel("Waiting time = time spent in the READY queue. The green row has the lowest average waiting time. "
                            "Time spent in WAITING (I/O) is not counted as waiting time.");
    note->setWordWrap(true);
    col->addWidget(note);
    dlg.exec();
}

void MainWindow::exportLog()
{
    const QString path = QFileDialog::getSaveFileName(this, "Export activity log", "process_log.txt",
                                                      "Text files (*.txt)");
    if (path.isEmpty()) return;
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Export failed", "Could not write the file.");
        return;
    }
    QTextStream out(&file);
    out << logView_->toPlainText() << "\n";
    statusBar()->showMessage("Log exported to " + path, 5000);
}

void MainWindow::clearLog() { logView_->clear(); }

// ------------------------------------------------------ reactions / refreshing
void MainWindow::onAlgorithmChanged()
{
    SchedulingAlgorithm alg = SchedulingAlgorithm::FCFS;
    if (algoCombo_->currentIndex() == 1) alg = SchedulingAlgorithm::SJF;
    if (algoCombo_->currentIndex() == 2) alg = SchedulingAlgorithm::RoundRobin;
    engine_.scheduler().setAlgorithm(alg);
    engine_.scheduler().setTimeQuantum(quantumSpin_->value());
    quantumSpin_->setEnabled(alg == SchedulingAlgorithm::RoundRobin && !engine_.sessionLocked());
    algoCombo_->setToolTip(engine_.scheduler().description());
    refreshUi();
}

void MainWindow::applySpeed()
{
    static const int intervals[3] = {1600, 1000, 450};
    double ms = intervals[qBound(0, speedCombo_->currentIndex(), 2)];
    if (presentation_) ms *= 1.35;                       // slightly slower for the audience
    engine_.setTickIntervalMs(static_cast<int>(ms));
    scenarioTimer_->setInterval(static_cast<int>(ms));
    diagram_->setAnimationDuration(qMin(1200, static_cast<int>(ms * 0.55)));
}

void MainWindow::setBanner(const QString &message, const QString &explanation)
{
    QString html = "<b>" + message.toHtmlEscaped() + "</b>";
    if (eduCheck_->isChecked() && !explanation.isEmpty())
        html += "<br><span style='color:#5F6F87'>" + explanation.toHtmlEscaped() + "</span>";
    bannerLabel_->setText(html);
}

void MainWindow::onStateChanged(int pid, ProcessState from, ProcessState to, const QString &message)
{
    QString explanation = transitionExplanation(from, to);
    const Process *process = pm_.find(pid);
    if (to == ProcessState::Terminated && process && !process->completedNormally)
        explanation = "The process was terminated before finishing its CPU burst.";
    setBanner(message, explanation);
}

void MainWindow::onEventLogged(int time, const QString &text)
{
    const QString stamp = QString("[%1:%2] ").arg(time / 60, 2, 10, QChar('0')).arg(time % 60, 2, 10, QChar('0'));
    logView_->appendPlainText(stamp + text);
}

void MainWindow::onSelectionChanged()
{
    if (reloading_) return;
    const QModelIndex idx = table_->currentIndex();
    selectedPid_ = (idx.isValid() && idx.row() < pm_.processes().size()) ? pm_.processes()[idx.row()].pid : -1;
    diagram_->setSelectedPid(selectedPid_);
    const Process *p = pm_.find(selectedPid_);
    if (p) showStateExplanation(p->state);
    refreshUi();
}

void MainWindow::selectPid(int pid)
{
    for (int row = 0; row < pm_.processes().size(); ++row) {
        if (pm_.processes()[row].pid == pid) {
            table_->selectRow(row);
            return;
        }
    }
}

void MainWindow::showStateExplanation(ProcessState state)
{
    eduLabel_->setText(QString("<b style='color:%1'>%2</b><br>%3")
                           .arg(Theme::stateColor(state).name(), stateToString(state), stateExplanation(state)));
}

void MainWindow::updateButtons()
{
    const auto rs = engine_.runState();
    const bool running = (rs == SimulationEngine::RunState::Running);
    const bool paused = (rs == SimulationEngine::RunState::Paused);
    const bool scenarioRunning = scenarioTimer_->isActive();
    const bool busy = running || scenarioRunning;
    const bool any = !pm_.processes().isEmpty();
    const bool finished = pm_.allFinished();
    bool hasAdmittableNew = false;
    for (const Process &process : pm_.processes()) {
        if (process.state == ProcessState::New && process.arrivalTime <= pm_.clock()) {
            hasAdmittableNew = true;
            break;
        }
    }

    const bool canRun = scenarioMode_
        ? !scenarioRunning && !scenarioAutoPaused_ && any && !finished
        : rs == SimulationEngine::RunState::Stopped && any && !finished;
    startButton_->setEnabled(canRun);
    pauseButton_->setEnabled(running || scenarioRunning);
    resumeButton_->setEnabled(paused || (scenarioMode_ && scenarioAutoPaused_));
    scheduleButton_->setEnabled(!busy && !scenarioAutoPaused_ && any && !finished);
    stepButton_->setEnabled(!busy && !scenarioAutoPaused_ && any && !finished);
    admitButton_->setEnabled(!busy && !scenarioAutoPaused_ && hasAdmittableNew);
    blockButton_->setEnabled(!busy && pm_.runningPid() != -1);
    interruptButton_->setEnabled(!busy && pm_.runningPid() != -1);
    unblockButton_->setEnabled(!busy
                               && (pm_.countInState(ProcessState::Waiting) > 0
                                   || pm_.countInState(ProcessState::SuspendedWaiting) > 0));
    createButton_->setEnabled(!busy && !scenarioAutoPaused_);
    musicPlayerButton_->setEnabled(!busy && !scenarioAutoPaused_);
    sampleButton_->setEnabled(!busy && !scenarioAutoPaused_);
    const Process *selected = selectedPid_ == -1 ? nullptr : pm_.find(selectedPid_);
    suspendButton_->setEnabled(!busy && !scenarioAutoPaused_ && selected
                               && selected->state == ProcessState::Ready);
    suspendWaitingButton_->setEnabled(!busy && !scenarioAutoPaused_ && selected
                                      && selected->state == ProcessState::Waiting);
    resumeSuspendedButton_->setEnabled(!busy && !scenarioAutoPaused_ && selected
                                       && selected->state == ProcessState::SuspendedReady);
    completeSuspendedIoButton_->setEnabled(!busy && !scenarioAutoPaused_ && selected
                                           && selected->state == ProcessState::SuspendedWaiting);
    resumeBlockedButton_->setEnabled(!busy && !scenarioAutoPaused_ && selected
                                     && selected->state == ProcessState::SuspendedWaiting);
    const bool hasSelectedLiveProcess = selected && selected->state != ProcessState::Terminated;
    const bool hasTerminationTarget = hasSelectedLiveProcess || pm_.runningPid() != -1;
    terminateButton_->setEnabled(!busy && !scenarioAutoPaused_ && hasTerminationTarget);
    restartDemoButton_->setEnabled(demoMode_);
    stopDemoButton_->setEnabled(running || paused || scenarioRunning || scenarioAutoPaused_);
    algoCombo_->setEnabled(!scenarioMode_ && !engine_.sessionLocked());
    quantumSpin_->setEnabled(engine_.scheduler().algorithm() == SchedulingAlgorithm::RoundRobin
                             && !scenarioMode_ && !engine_.sessionLocked());
    scenarioNextButton_->setEnabled(scenarioMode_
                                    && currentScenarioIndex_ >= 0
                                    && currentScenarioIndex_ < scenarios_.size()
                                    && scenarioStepIndex_ < scenarios_[currentScenarioIndex_].steps.size()
                                    && !busy);
    scenarioResetButton_->setEnabled(currentScenarioIndex_ >= 0);
    scenarioFullScreenButton_->setEnabled(scenarioMode_);
}

// Redraws everything that shows numbers. All values come from pm_ / engine_.
void MainWindow::refreshUi()
{
    if (!statValues_[0] || !table_ || !gantt_) return;   // still building the window

    // header
    const auto rs = engine_.runState();
    QString status = "STOPPED", color = "#687386";
    if (rs == SimulationEngine::RunState::Running) { status = "RUNNING"; color = "#168A52"; }
    else if (rs == SimulationEngine::RunState::Paused) { status = "PAUSED"; color = "#B56D00"; }
    else if (pm_.allFinished()) { status = "FINISHED"; color = "#326ED4"; }
    statusLabel_->setText("Status: " + status);
    statusLabel_->setStyleSheet(QString("font-size:14px; font-weight:bold; color:%1;").arg(color));
    const int t = pm_.clock();
    timeLabel_->setText(QString("Time: %1 (%2:%3)").arg(t).arg(t / 60, 2, 10, QChar('0')).arg(t % 60, 2, 10, QChar('0')));
    activeLabel_->setText(QString("Active: %1 | CPU: %2%")
                              .arg(pm_.processes().size() - pm_.countInState(ProcessState::Terminated))
                              .arg(engine_.cpuUtilization(), 0, 'f', 0));
    demoBadge_->setVisible(demoMode_);
    updateQueueSummary();
    updateScenarioPanel();

    // statistics
    statValues_[0]->setText(QString::number(pm_.countInState(ProcessState::New)));
    statValues_[1]->setText(QString::number(pm_.countInState(ProcessState::Ready)));
    statValues_[2]->setText(QString::number(pm_.countInState(ProcessState::Running)));
    statValues_[3]->setText(QString::number(pm_.countInState(ProcessState::Waiting)));
    statValues_[4]->setText(QString::number(pm_.countInState(ProcessState::SuspendedReady)));
    statValues_[5]->setText(QString::number(pm_.countInState(ProcessState::SuspendedWaiting)));
    statValues_[6]->setText(QString::number(pm_.countInState(ProcessState::Terminated)));

    // table + Gantt chart
    model_->refresh();
    gantt_->refresh();
    QScrollBar *bar = ganttScroll_->horizontalScrollBar();
    QTimer::singleShot(0, bar, [bar]() { bar->setValue(bar->maximum()); });

    updateButtons();
}
