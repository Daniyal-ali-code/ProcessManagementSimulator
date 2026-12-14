#pragma once
// Theme.h - process-state colours and the application style sheet.

#include <QColor>
#include <QString>
#include "Process.h"

namespace Theme {

// One identifying colour per state (same colours in diagram, table and statistics).
inline QColor stateColor(ProcessState s)
{
    switch (s) {
    case ProcessState::New:        return QColor("#4C8DFF"); // blue
    case ProcessState::Ready:      return QColor("#A66CFF"); // purple
    case ProcessState::Running:    return QColor("#3DDC84"); // green
    case ProcessState::Waiting:    return QColor("#FFA640"); // orange
    case ProcessState::Terminated: return QColor("#8A93A6"); // gray
    case ProcessState::SuspendedReady: return QColor("#39C6D6"); // cyan
    case ProcessState::SuspendedWaiting: return QColor("#E07AD8"); // pink
    }
    return QColor("#FFFFFF");
}

// Each PID gets its own colour so tokens stay recognisable.
inline QColor pidColor(int pid) { return QColor::fromHsv((pid * 47) % 360, 170, 190); }

inline QString styleSheet()
{
    return QString(R"(
QWidget { background-color: #F5F7FC; color: #1D2940; font-size: 12px; }
QLabel, QCheckBox { background: transparent; }
QFrame#header, QFrame#card { background: #FFFFFF; border: 1px solid #DCE3EF; border-radius: 10px; }
QFrame#header QLabel, QFrame#card QLabel { background: transparent; }
QLabel#title { font-size: 18px; font-weight: bold; color: #17233B; }
QLabel#subtitle { color: #66748C; font-size: 11px; }
QLabel#cardTitle { color: #66748C; font-size: 10px; font-weight: bold; }
QLabel#cardValue { font-size: 18px; font-weight: bold; color: #17233B; }
QLabel#banner { background: #F0F3FB; border: 1px solid #D8E0F0; border-radius: 8px; padding: 7px 11px; }
QLabel#demoBadge { background: #F5B74D; color: #332407; font-weight: bold; border-radius: 7px; padding: 4px 9px; }
QGroupBox { background: #FFFFFF; border: 1px solid #DCE3EF; border-radius: 9px;
            margin-top: 13px; padding: 10px 8px 8px 8px; font-weight: bold; }
QGroupBox::title { subcontrol-origin: margin; left: 11px; padding: 0 5px; color: #3B5278; background: #F5F7FC; }
QPushButton { background: #F0F3F9; border: 1px solid #D6DEEB; border-radius: 6px; padding: 6px 8px; }
QPushButton:hover { background: #E6ECF7; }
QPushButton:pressed { background: #DCE5F5; }
QPushButton:disabled { color: #9AA5B6; background: #F4F6FA; border-color: #E5E9F0; }
QPushButton:checked { background: #DCE7FF; border-color: #9DB8F5; }
QPushButton#demoButton { background: #DDF4E8; color: #17653E; border: 1px solid #B9E6CD; font-weight: bold; }
QPushButton#demoButton:hover { background: #C8EED9; }
QPushButton#dangerButton { background: #FCE8E8; color: #9B3030; border-color: #F1CACA; }
QPushButton#dangerButton:disabled { background: #F4F6FA; border-color: #E5E9F0; }
QComboBox, QSpinBox, QLineEdit { background: #FFFFFF; border: 1px solid #D6DEEB; border-radius: 5px; padding: 4px 6px; }
QComboBox QAbstractItemView { background: #FFFFFF; selection-background-color: #DCE7FF; }
QListWidget { background: #FFFFFF; border: 1px solid #E1E6EF; border-radius: 6px; padding: 3px; }
QListWidget::item { padding: 7px 6px; border-radius: 4px; }
QListWidget::item:selected { background: #E7EEFF; color: #1C428B; }
QTableView, QTableWidget { background: #FFFFFF; gridline-color: #E7EBF2; border: 1px solid #E1E6EF;
            border-radius: 6px; selection-background-color: #E4ECFC; }
QHeaderView::section { background: #F1F4F9; color: #53627B; padding: 5px; border: none; font-weight: bold; }
QPlainTextEdit { background: #FFFFFF; border: 1px solid #E1E6EF; border-radius: 6px;
                 font-family: monospace; font-size: 11px; }
QProgressBar { background: #F1F4F9; border: 1px solid #DCE3EF; border-radius: 5px; text-align: center; }
QProgressBar::chunk { background: #3DDC84; border-radius: 4px; }
QFrame#queueStrip { background: #FFFFFF; border: 1px solid #DCE3EF; border-radius: 7px; }
QScrollArea { border: none; }
QScrollBar:vertical { background: #F5F7FC; width: 9px; }
QScrollBar::handle:vertical { background: #C8D1E0; border-radius: 4px; min-height: 24px; }
QScrollBar:horizontal { background: #F5F7FC; height: 9px; }
QScrollBar::handle:horizontal { background: #C8D1E0; border-radius: 4px; min-width: 24px; }
QScrollBar::add-line, QScrollBar::sub-line { width: 0; height: 0; }
QGraphicsView { background-color: #0C1020; border: 1px solid #DCE3EF; border-radius: 9px; }
QToolTip { background: #FFFFFF; color: #1D2940; border: 1px solid #D6DEEB; }
)");
}

} // namespace Theme
