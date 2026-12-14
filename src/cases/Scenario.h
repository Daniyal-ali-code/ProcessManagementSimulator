#pragma once

#include "../Scheduler.h"

class SimulationEngine;

struct ScenarioProcess {
    QString name;
    int burstTime;
    int ioAfter;
    int ioDuration;
};

// These are the simple actions a case can perform on the real simulator.
enum class ScenarioAction {
    Admit,
    Schedule,
    Tick,
    Block,
    Unblock,
    Suspend,
    Resume,
    Terminate
};

struct ScenarioStep {
    ScenarioAction action;
    int processNumber; // 1 means P1; zero is not used by the current cases
    int waitTicks;     // used by Block: -1 means wait for a manual event
    QString expectedTransition;
    QString reason;
};

struct ScenarioDefinition {
    QString title;
    QString description;
    SchedulingAlgorithm algorithm;
    int quantum;
    QVector<ScenarioProcess> processes;
    QVector<ScenarioStep> steps;
};

QVector<ScenarioDefinition> scenarioCatalog();
bool executeScenarioStep(const ScenarioStep &step, int pid,
                         ProcessManager &manager, SimulationEngine &engine);
