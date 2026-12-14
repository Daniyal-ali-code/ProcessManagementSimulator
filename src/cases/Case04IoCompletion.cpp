#include "Scenario.h"

ScenarioDefinition makeCase04IoCompletion()
{
    return {
        "Case 4 - I/O completion",
        "See that I/O completion returns a process to READY before it can run again.",
        SchedulingAlgorithm::FCFS,
        2,
        {{"One-step I/O job", 3, 1, 1}},
        {
            {ScenarioAction::Admit, 1, -1, "NEW -> READY",
             "The operating system admits the process."},
            {ScenarioAction::Schedule, 1, -1, "READY -> RUNNING",
             "The scheduler dispatches the process."},
            {ScenarioAction::Tick, 1, -1, "RUNNING -> WAITING",
             "The process requests I/O after one CPU unit."},
            {ScenarioAction::Tick, 1, -1, "WAITING -> READY",
             "I/O finishes. The process must return to READY before being scheduled."},
            {ScenarioAction::Schedule, 1, -1, "READY -> RUNNING",
             "The scheduler now selects the process from READY."},
            {ScenarioAction::Tick, 1, -1, "RUNNING continues",
             "The process has one CPU unit left."},
            {ScenarioAction::Tick, 1, -1, "RUNNING -> TERMINATED",
             "The process uses its last CPU unit and finishes."}
        }
    };
}
