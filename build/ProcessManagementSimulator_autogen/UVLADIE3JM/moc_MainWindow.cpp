/****************************************************************************
** Meta object code from reading C++ file 'MainWindow.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/MainWindow.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'MainWindow.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.12.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {
struct qt_meta_tag_ZN10MainWindowE_t {};
} // unnamed namespace

template <> constexpr inline auto MainWindow::qt_create_metaobjectdata<qt_meta_tag_ZN10MainWindowE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "MainWindow",
        "createProcessDialog",
        "",
        "addMusicPlayerProcess",
        "addSampleProcesses",
        "startSimulation",
        "pauseSimulation",
        "resumeSimulation",
        "stepOnce",
        "scheduleNext",
        "admitProcess",
        "interruptProcess",
        "blockProcess",
        "unblockProcess",
        "suspendProcess",
        "suspendWaitingProcess",
        "resumeSuspendedProcess",
        "completeSuspendedIo",
        "resumeBlockedProcess",
        "terminateProcess",
        "resetSimulation",
        "loadScenario",
        "index",
        "resetScenario",
        "runNextScenarioStep",
        "viewScenarioFullScreen",
        "openManualMode",
        "startDemo",
        "stopDemo",
        "restartDemo",
        "togglePresentation",
        "on",
        "showComparison",
        "exportLog",
        "clearLog",
        "onAlgorithmChanged",
        "applySpeed",
        "onStateChanged",
        "pid",
        "ProcessState",
        "from",
        "to",
        "message",
        "onEventLogged",
        "time",
        "text",
        "onSelectionChanged",
        "selectPid",
        "showStateExplanation",
        "state",
        "refreshUi"
    };

    QtMocHelpers::UintData qt_methods {
        // Slot 'createProcessDialog'
        QtMocHelpers::SlotData<void()>(1, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'addMusicPlayerProcess'
        QtMocHelpers::SlotData<void()>(3, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'addSampleProcesses'
        QtMocHelpers::SlotData<void()>(4, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'startSimulation'
        QtMocHelpers::SlotData<void()>(5, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'pauseSimulation'
        QtMocHelpers::SlotData<void()>(6, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'resumeSimulation'
        QtMocHelpers::SlotData<void()>(7, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'stepOnce'
        QtMocHelpers::SlotData<void()>(8, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'scheduleNext'
        QtMocHelpers::SlotData<void()>(9, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'admitProcess'
        QtMocHelpers::SlotData<void()>(10, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'interruptProcess'
        QtMocHelpers::SlotData<void()>(11, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'blockProcess'
        QtMocHelpers::SlotData<void()>(12, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'unblockProcess'
        QtMocHelpers::SlotData<void()>(13, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'suspendProcess'
        QtMocHelpers::SlotData<void()>(14, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'suspendWaitingProcess'
        QtMocHelpers::SlotData<void()>(15, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'resumeSuspendedProcess'
        QtMocHelpers::SlotData<void()>(16, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'completeSuspendedIo'
        QtMocHelpers::SlotData<void()>(17, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'resumeBlockedProcess'
        QtMocHelpers::SlotData<void()>(18, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'terminateProcess'
        QtMocHelpers::SlotData<void()>(19, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'resetSimulation'
        QtMocHelpers::SlotData<void()>(20, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'loadScenario'
        QtMocHelpers::SlotData<void(int)>(21, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 22 },
        }}),
        // Slot 'resetScenario'
        QtMocHelpers::SlotData<void()>(23, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'runNextScenarioStep'
        QtMocHelpers::SlotData<void()>(24, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'viewScenarioFullScreen'
        QtMocHelpers::SlotData<void()>(25, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'openManualMode'
        QtMocHelpers::SlotData<void()>(26, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'startDemo'
        QtMocHelpers::SlotData<void()>(27, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'stopDemo'
        QtMocHelpers::SlotData<void()>(28, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'restartDemo'
        QtMocHelpers::SlotData<void()>(29, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'togglePresentation'
        QtMocHelpers::SlotData<void(bool)>(30, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Bool, 31 },
        }}),
        // Slot 'showComparison'
        QtMocHelpers::SlotData<void()>(32, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'exportLog'
        QtMocHelpers::SlotData<void()>(33, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'clearLog'
        QtMocHelpers::SlotData<void()>(34, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onAlgorithmChanged'
        QtMocHelpers::SlotData<void()>(35, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'applySpeed'
        QtMocHelpers::SlotData<void()>(36, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onStateChanged'
        QtMocHelpers::SlotData<void(int, ProcessState, ProcessState, const QString &)>(37, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 38 }, { 0x80000000 | 39, 40 }, { 0x80000000 | 39, 41 }, { QMetaType::QString, 42 },
        }}),
        // Slot 'onEventLogged'
        QtMocHelpers::SlotData<void(int, const QString &)>(43, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 44 }, { QMetaType::QString, 45 },
        }}),
        // Slot 'onSelectionChanged'
        QtMocHelpers::SlotData<void()>(46, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'selectPid'
        QtMocHelpers::SlotData<void(int)>(47, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 38 },
        }}),
        // Slot 'showStateExplanation'
        QtMocHelpers::SlotData<void(ProcessState)>(48, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 39, 49 },
        }}),
        // Slot 'refreshUi'
        QtMocHelpers::SlotData<void()>(50, 2, QMC::AccessPrivate, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<MainWindow, qt_meta_tag_ZN10MainWindowE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject MainWindow::staticMetaObject = { {
    QMetaObject::SuperData::link<QMainWindow::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN10MainWindowE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN10MainWindowE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN10MainWindowE_t>.metaTypes,
    nullptr
} };

void MainWindow::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<MainWindow *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->createProcessDialog(); break;
        case 1: _t->addMusicPlayerProcess(); break;
        case 2: _t->addSampleProcesses(); break;
        case 3: _t->startSimulation(); break;
        case 4: _t->pauseSimulation(); break;
        case 5: _t->resumeSimulation(); break;
        case 6: _t->stepOnce(); break;
        case 7: _t->scheduleNext(); break;
        case 8: _t->admitProcess(); break;
        case 9: _t->interruptProcess(); break;
        case 10: _t->blockProcess(); break;
        case 11: _t->unblockProcess(); break;
        case 12: _t->suspendProcess(); break;
        case 13: _t->suspendWaitingProcess(); break;
        case 14: _t->resumeSuspendedProcess(); break;
        case 15: _t->completeSuspendedIo(); break;
        case 16: _t->resumeBlockedProcess(); break;
        case 17: _t->terminateProcess(); break;
        case 18: _t->resetSimulation(); break;
        case 19: _t->loadScenario((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 20: _t->resetScenario(); break;
        case 21: _t->runNextScenarioStep(); break;
        case 22: _t->viewScenarioFullScreen(); break;
        case 23: _t->openManualMode(); break;
        case 24: _t->startDemo(); break;
        case 25: _t->stopDemo(); break;
        case 26: _t->restartDemo(); break;
        case 27: _t->togglePresentation((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 28: _t->showComparison(); break;
        case 29: _t->exportLog(); break;
        case 30: _t->clearLog(); break;
        case 31: _t->onAlgorithmChanged(); break;
        case 32: _t->applySpeed(); break;
        case 33: _t->onStateChanged((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<ProcessState>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<ProcessState>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[4]))); break;
        case 34: _t->onEventLogged((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 35: _t->onSelectionChanged(); break;
        case 36: _t->selectPid((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 37: _t->showStateExplanation((*reinterpret_cast<std::add_pointer_t<ProcessState>>(_a[1]))); break;
        case 38: _t->refreshUi(); break;
        default: ;
        }
    }
}

const QMetaObject *MainWindow::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *MainWindow::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN10MainWindowE_t>.strings))
        return static_cast<void*>(this);
    return QMainWindow::qt_metacast(_clname);
}

int MainWindow::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 39)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 39;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 39)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 39;
    }
    return _id;
}
QT_WARNING_POP
