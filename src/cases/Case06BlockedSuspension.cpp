#include "Scenario.h"

ScenarioDefinition makeCase06BlockedSuspension()
{
    return {
        "Case 6 - Blocked suspension",
        "Block a running process for an event, then suspend it while that event is pending.",
        SchedulingAlgorithm::FCFS,
        2,
        {{"Blocked process", 3, 0, 0}},
        {
            {ScenarioAction::Admit, 1, -1, "NEW -> READY",
             "The process joins the Ready Queue."},
            {ScenarioAction::Schedule, 1, -1, "READY -> RUNNING",
             "The scheduler gives it the CPU."},
            {ScenarioAction::Block, 1, -1, "RUNNING -> WAITING",
             "The process waits for a manually completed event."},
            {ScenarioAction::Suspend, 1, -1, "WAITING -> BLOCKED SUSPENDED",
             "The process is blocked and is also moved out of main memory."},
            {ScenarioAction::Unblock, 1, -1, "BLOCKED SUSPENDED -> READY SUSPENDED",
             "The event completes, but the process must still be resumed into memory."},
            {ScenarioAction::Resume, 1, -1, "READY SUSPENDED -> READY",
             "The process returns to memory and joins the Ready Queue."},
            {ScenarioAction::Schedule, 1, -1, "READY -> RUNNING",
             "The scheduler dispatches the resumed process."},
            {ScenarioAction::Tick, 1, -1, "RUNNING continues",
             "The process has two CPU units left."},
            {ScenarioAction::Tick, 1, -1, "RUNNING continues",
             "The process has one CPU unit left."},
            {ScenarioAction::Tick, 1, -1, "RUNNING -> TERMINATED",
             "The process uses its final CPU unit and finishes."}
        }
    };
}
