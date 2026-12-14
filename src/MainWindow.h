#pragma once
// MainWindow.h - the GUI. It only shows data from ProcessManager / SimulationEngine
// and forwards button clicks to them. No scheduling logic lives here.

#include <QMainWindow>
#include "ProcessManager.h"
#include "SimulationEngine.h"
#include "cases/Scenario.h"

class QCheckBox;
class QBoxLayout;
class QComboBox;
class QFrame;
class QGroupBox;
class QGridLayout;
class QLabel;
class QListWidget;
class QPlainTextEdit;
class QPushButton;
class QResizeEvent;
class QScrollArea;
class QShowEvent;
class QSpinBox;
class QTableView;
class QTimer;
class GanttChart;
class ProcessTableModel;
class StateDiagram;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

protected:
    void showEvent(QShowEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private slots:
    // process creation
    void createProcessDialog();
    void addMusicPlayerProcess();
    void addSampleProcesses();
    // simulation controls
    void startSimulation();
    void pauseSimulation();
    void resumeSimulation();
    void stepOnce();
    void scheduleNext();
    void admitProcess();
    void interruptProcess();
    void blockProcess();
    void unblockProcess();
    void suspendProcess();
    void suspendWaitingProcess();
    void resumeSuspendedProcess();
    void completeSuspendedIo();
    void resumeBlockedProcess();
    void terminateProcess();
    void resetSimulation();
    void loadScenario(int index);
    void resetScenario();
    void runNextScenarioStep();
    void viewScenarioFullScreen();
    void openManualMode();
    // demo / presentation
    void startDemo();
    void stopDemo();
    void restartDemo();
    void togglePresentation(bool on);
    // extras
    void showComparison();
    void exportLog();
    void clearLog();
    // reactions to the simulation
    void onAlgorithmChanged();
    void applySpeed();
    void onStateChanged(int pid, ProcessState from, ProcessState to, const QString &message);
    void onEventLogged(int time, const QString &text);
    void onSelectionChanged();
    void selectPid(int pid);
    void showStateExplanation(ProcessState state);
    void refreshUi();

private:
    QWidget *buildHeader();
    QWidget *buildStatsStrip();
    QWidget *buildLeftPanel();
    QWidget *buildCenter();
    QWidget *buildRightPanel();
    QWidget *buildBottomControls();
    QPushButton *makeButton(const QString &text, const QString &shortcut = QString(), const char *objectName = nullptr);
    void connectSignals();
    void loadDemoProcesses();
    void updateButtons();
    void updateModeVisibility();
    void updateResponsiveLayout();
    void leaveGuidedMode();
    void updateScenarioPanel();
    void updateQueueSummary();
    QString scenarioActionText(const ScenarioStep &step) const;
    void setBanner(const QString &message, const QString &explanation);

    // --- the simulation (the single source of truth) ---
    ProcessManager pm_;
    SimulationEngine engine_;

    // --- widgets ---
    ProcessTableModel *model_ = nullptr;
    StateDiagram *diagram_ = nullptr;
    GanttChart *gantt_ = nullptr;
    QScrollArea *ganttScroll_ = nullptr;
    QTableView *table_ = nullptr;
    QPlainTextEdit *logView_ = nullptr;
    QLabel *bannerLabel_ = nullptr;
    QLabel *cpuStatusLabel_ = nullptr;
    QLabel *readyQueueLabel_ = nullptr;
    QLabel *waitingQueueLabel_ = nullptr;
    QLabel *scenarioDescriptionLabel_ = nullptr;
    QLabel *scenarioProgressLabel_ = nullptr;
    QLabel *scenarioStateLabel_ = nullptr;
    QLabel *scenarioNextLabel_ = nullptr;
    QLabel *scenarioReasonLabel_ = nullptr;

    QLabel *statusLabel_ = nullptr, *timeLabel_ = nullptr, *activeLabel_ = nullptr;
    QLabel *demoBadge_ = nullptr;
    QLabel *statValues_[7] = {};
    QLabel *eduLabel_ = nullptr;
    QGroupBox *eduGroup_ = nullptr;

    QGroupBox *schedGroup_ = nullptr, *procGroup_ = nullptr, *activeProcessesGroup_ = nullptr;
    QGroupBox *suspendGroup_ = nullptr;
    QGroupBox *demoControlsGroup_ = nullptr;
    QGroupBox *scenarioGroup_ = nullptr;
    QGroupBox *activityLogGroup_ = nullptr;
    QWidget *rightPanel_ = nullptr;
    QWidget *bottomControls_ = nullptr;
    QWidget *leftPanel_ = nullptr;
    QWidget *centerPanel_ = nullptr;
    QScrollArea *dashboardScroll_ = nullptr;
    QTimer *scenarioTimer_ = nullptr;
    QBoxLayout *headerLayout_ = nullptr;
    QBoxLayout *headerMetricsLayout_ = nullptr;
    QBoxLayout *bodyLayout_ = nullptr;
    QBoxLayout *bottomLayout_ = nullptr;
    QGridLayout *statsGrid_ = nullptr;
    QGridLayout *processGrid_ = nullptr;
    QGridLayout *suspendGrid_ = nullptr;
    QVector<QWidget *> statCards_;
    QVector<QPushButton *> processButtons_;
    QPushButton *demoButton_ = nullptr, *restartDemoButton_ = nullptr, *stopDemoButton_ = nullptr;
    QPushButton *createButton_ = nullptr, *sampleButton_ = nullptr, *musicPlayerButton_ = nullptr;
    QPushButton *startButton_ = nullptr, *pauseButton_ = nullptr, *resumeButton_ = nullptr;
    QPushButton *scheduleButton_ = nullptr, *stepButton_ = nullptr;
    QPushButton *admitButton_ = nullptr, *interruptButton_ = nullptr;
    QPushButton *blockButton_ = nullptr, *unblockButton_ = nullptr, *terminateButton_ = nullptr;
    QPushButton *suspendButton_ = nullptr, *resumeSuspendedButton_ = nullptr;
    QPushButton *suspendWaitingButton_ = nullptr, *completeSuspendedIoButton_ = nullptr;
    QPushButton *resumeBlockedButton_ = nullptr;
    QPushButton *scenarioNextButton_ = nullptr, *scenarioResetButton_ = nullptr;
    QPushButton *scenarioFullScreenButton_ = nullptr;
    QPushButton *manualModeButton_ = nullptr;
    QPushButton *resetButton_ = nullptr, *presentationButton_ = nullptr;
    QPushButton *clearLogButton_ = nullptr, *exportLogButton_ = nullptr;
    QComboBox *algoCombo_ = nullptr, *speedCombo_ = nullptr;
    QListWidget *scenarioList_ = nullptr;
    QSpinBox *quantumSpin_ = nullptr;
    QCheckBox *eduCheck_ = nullptr;

    int selectedPid_ = -1;
    bool demoMode_ = false;
    bool presentation_ = false;
    bool reloading_ = false;
    bool scenarioAutoPaused_ = false;
    int sampleCounter_ = 0;
    QVector<ScenarioDefinition> scenarios_;
    QVector<int> scenarioPids_;
    int currentScenarioIndex_ = -1;
    int scenarioStepIndex_ = 0;
    int scenarioLastProcessNumber_ = 1;
    bool scenarioMode_ = false;
};
