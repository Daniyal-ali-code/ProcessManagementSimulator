#include "Scenario.h"

ScenarioDefinition makeCase05ReadySuspension()
{
    return {
        "Case 5 - Ready suspension",
        "Suspend a process that is ready, then resume it back into the Ready Queue.",
        SchedulingAlgorithm::FCFS,
        2,
        {{"Ready process", 3, 0, 0}},
        {
            {ScenarioAction::Admit, 1, -1, "NEW -> READY",
             "The process is ready to run but is waiting for CPU allocation."},
            {ScenarioAction::Suspend, 1, -1, "READY -> READY SUSPENDED",
             "The process is removed from main memory while remaining ready."},
            {ScenarioAction::Resume, 1, -1, "READY SUSPENDED -> READY",
             "The process returns to memory and re-enters the Ready Queue."},
            {ScenarioAction::Schedule, 1, -1, "READY -> RUNNING",
             "The scheduler can now dispatch the resumed process."},
            {ScenarioAction::Tick, 1, -1, "RUNNING continues",
             "The process has two CPU units left."},
            {ScenarioAction::Tick, 1, -1, "RUNNING continues",
             "The process has one CPU unit left."},
            {ScenarioAction::Tick, 1, -1, "RUNNING -> TERMINATED",
             "The process uses its final CPU unit and finishes."}
        }
    };
}
