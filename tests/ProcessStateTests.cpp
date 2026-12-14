#include "../src/ProcessManager.h"
#include "../src/ProcessTableModel.h"
#include "../src/SimulationEngine.h"
#include "../src/cases/Scenario.h"

#include <QCoreApplication>
#include <QTextStream>

static bool check(bool passed, const QString &message)
{
    if (!passed)
        QTextStream(stderr) << "FAILED: " << message << Qt::endl;
    return passed;
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    bool passed = true;

    ProcessManager manager;
    const int readyPid = manager.createProcess("Ready example", 4, 1, 0);
    passed &= check(manager.admit(readyPid), "admit a new process");
    passed &= check(manager.suspend(readyPid), "suspend a READY process");
    passed &= check(manager.find(readyPid)->state == ProcessState::SuspendedReady,
                    "READY changes to READY SUSPENDED");
    passed &= check(manager.readyQueue().isEmpty(), "suspended process leaves the ready queue");
    passed &= check(manager.resumeSuspended(readyPid), "resume a READY SUSPENDED process");
    passed &= check(manager.find(readyPid)->state == ProcessState::Ready,
                    "resumed process returns to READY");
    passed &= check(!manager.complete(readyPid)
                        && manager.find(readyPid)->state == ProcessState::Ready,
                    "a READY process cannot be marked as normally completed");

    ProcessManager cpuManager;
    const int firstPid = cpuManager.createProcess("First CPU process", 3, 1, 0);
    const int secondPid = cpuManager.createProcess("Second CPU process", 3, 1, 0);
    cpuManager.admit(firstPid);
    cpuManager.admit(secondPid);
    passed &= check(cpuManager.dispatch(firstPid), "dispatch the first Ready process");
    passed &= check(!cpuManager.dispatch(secondPid)
                        && cpuManager.runningPid() == firstPid
                        && cpuManager.find(secondPid)->state == ProcessState::Ready,
                    "a second process cannot take an occupied single CPU");

    ProcessManager pcbManager;
    const int musicPid = pcbManager.createProcess("Music Player", 6, 1, 0, 3, 2);
    ProcessTableModel pcbModel(&pcbManager);
    passed &= check(pcbModel.columnCount() == 9
                        && pcbModel.headerData(8, Qt::Horizontal, Qt::DisplayRole).toString() == "Pending I/O"
                        && pcbModel.data(pcbModel.index(0, 8), Qt::DisplayRole).toString() == "After 3 CPU",
                    "the PCB table displays process data and pending I/O");
    pcbManager.admit(musicPid);
    pcbManager.dispatch(musicPid);
    pcbManager.block(musicPid, -1, "manual I/O test");
    passed &= check(pcbModel.data(pcbModel.index(0, 8), Qt::DisplayRole).toString() == "Manual unblock",
                    "the PCB table identifies manual I/O waits");

    ProcessManager ioManager;
    SimulationEngine engine(&ioManager);
    const int ioPid = ioManager.createProcess("I/O example", 3, 1, 0, 1, 2);

    engine.tick();
    passed &= check(ioManager.find(ioPid)->state == ProcessState::Waiting,
                    "process enters WAITING when its I/O request starts");
    passed &= check(!ioManager.dispatch(ioPid)
                        && ioManager.find(ioPid)->state == ProcessState::Waiting,
                    "a WAITING process cannot jump directly to RUNNING");
    passed &= check(ioManager.suspend(ioPid), "suspend a WAITING process");
    passed &= check(ioManager.find(ioPid)->state == ProcessState::SuspendedWaiting,
                    "WAITING changes to BLOCKED SUSPENDED");

    engine.tick();
    passed &= check(ioManager.find(ioPid)->waitTicksLeft == 1,
                    "I/O continues during the first suspended time unit");
    engine.tick();
    passed &= check(ioManager.find(ioPid)->state == ProcessState::SuspendedReady,
                    "completed I/O moves the process to READY SUSPENDED");
    passed &= check(ioManager.find(ioPid)->cpuTimeUsed == 1,
                    "the suspended process does not use CPU time");
    passed &= check(ioManager.resumeSuspended(ioPid), "resume after I/O completes");
    passed &= check(ioManager.find(ioPid)->state == ProcessState::Ready,
                    "resumed process joins READY after I/O completes");
    engine.tick();
    passed &= check(ioManager.find(ioPid)->cpuTimeUsed == 2,
                    "the resumed process can use the CPU");

    ProcessManager killedManager;
    const int killedPid = killedManager.createProcess("Killed example", 3, 1, 0);
    killedManager.admit(killedPid);
    killedManager.dispatch(killedPid);
    passed &= check(killedManager.terminate(killedPid), "terminate a running process by user request");
    passed &= check(!killedManager.find(killedPid)->completedNormally
                        && killedManager.killedCount() == 1,
                    "user termination is counted as abnormal, not successful completion");

    ProcessManager readyKillManager;
    const int readyKillPid = readyKillManager.createProcess("Ready kill", 2, 1, 0);
    readyKillManager.admit(readyKillPid);
    passed &= check(readyKillManager.terminate(readyKillPid)
                        && readyKillManager.readyQueue().isEmpty()
                        && readyKillManager.find(readyKillPid)->state == ProcessState::Terminated,
                    "terminating a READY process removes it from the ready queue");

    ProcessManager waitingKillManager;
    const int waitingKillPid = waitingKillManager.createProcess("Waiting kill", 3, 1, 0);
    waitingKillManager.admit(waitingKillPid);
    waitingKillManager.dispatch(waitingKillPid);
    waitingKillManager.block(waitingKillPid, -1, "test wait");
    passed &= check(waitingKillManager.terminate(waitingKillPid)
                        && waitingKillManager.find(waitingKillPid)->state == ProcessState::Terminated
                        && waitingKillManager.runningPid() == -1,
                    "terminating a WAITING process succeeds without leaving a CPU owner");

    // Every arrow in the reference process-state diagram must be a legal transition.
    const QVector<QPair<ProcessState, ProcessState>> diagramTransitions = {
        {ProcessState::New, ProcessState::Ready},
        {ProcessState::Ready, ProcessState::Running},
        {ProcessState::Running, ProcessState::Ready},
        {ProcessState::Running, ProcessState::Terminated},
        {ProcessState::Running, ProcessState::Waiting},
        {ProcessState::Waiting, ProcessState::Ready},
        {ProcessState::Ready, ProcessState::SuspendedReady},
        {ProcessState::SuspendedReady, ProcessState::Ready},
        {ProcessState::Waiting, ProcessState::SuspendedWaiting},
        {ProcessState::SuspendedWaiting, ProcessState::Waiting},
        {ProcessState::SuspendedWaiting, ProcessState::SuspendedReady}
    };
    for (const auto &transition : diagramTransitions) {
        passed &= check(isValidTransition(transition.first, transition.second),
                        QString("diagram transition %1 -> %2 is allowed")
                            .arg(stateToString(transition.first), stateToString(transition.second)));
    }

    ProcessManager suspendedResumeManager;
    const int suspendedResumePid = suspendedResumeManager.createProcess("Suspended wait resume", 4, 1, 0);
    suspendedResumeManager.admit(suspendedResumePid);
    suspendedResumeManager.dispatch(suspendedResumePid);
    suspendedResumeManager.block(suspendedResumePid, -1, "manual wait");
    suspendedResumeManager.suspend(suspendedResumePid);
    passed &= check(suspendedResumeManager.resumeSuspended(suspendedResumePid)
                        && suspendedResumeManager.find(suspendedResumePid)->state == ProcessState::Waiting,
                    "resuming BLOCKED SUSPENDED returns the process to WAITING, not READY");

    const QVector<ScenarioDefinition> scenarios = scenarioCatalog();
    passed &= check(scenarios.size() == 10, "all ten guided cases are registered");
    for (const ScenarioDefinition &scenario : scenarios) {
        ProcessManager caseManager;
        SimulationEngine caseEngine(&caseManager);
        caseEngine.scheduler().setAlgorithm(scenario.algorithm);
        caseEngine.scheduler().setTimeQuantum(scenario.quantum);

        QVector<int> pids;
        for (const ScenarioProcess &process : scenario.processes) {
            pids.append(caseManager.createProcess(process.name, process.burstTime, 1, 0,
                                                  process.ioAfter, process.ioDuration));
        }

        for (int stepIndex = 0; stepIndex < scenario.steps.size(); ++stepIndex) {
            const ScenarioStep &step = scenario.steps[stepIndex];
            const int pid = step.processNumber > 0 && step.processNumber <= pids.size()
                ? pids[step.processNumber - 1] : -1;
            const bool stepPassed = executeScenarioStep(step, pid, caseManager, caseEngine);
            passed &= check(stepPassed,
                            QString("%1, step %2 succeeds").arg(scenario.title).arg(stepIndex + 1));
        }

        passed &= check(caseManager.allFinished(),
                        QString("%1 finishes all its processes").arg(scenario.title));
        if (scenario.title.startsWith("Case 9"))
            passed &= check(caseManager.completedCount() == 1 && caseManager.killedCount() == 1,
                            "the termination case shows both normal and abnormal endings");
    }

    if (!passed)
        return 1;

    QTextStream(stdout) << "Process state and guided case tests passed." << Qt::endl;
    return 0;
}
