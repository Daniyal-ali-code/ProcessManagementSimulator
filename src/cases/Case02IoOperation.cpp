#include "Scenario.h"

ScenarioDefinition makeCase02IoOperation()
{
    return {
        "Case 2 - I/O operation",
        "A running process requests disk I/O, waits, then returns to finish its work.",
        SchedulingAlgorithm::FCFS,
        2,
        {{"Disk job", 3, 1, 2}},
        {
            {ScenarioAction::Admit, 1, -1, "NEW -> READY",
             "The process is admitted to the Ready Queue."},
            {ScenarioAction::Schedule, 1, -1, "READY -> RUNNING",
             "The scheduler gives the CPU to the process."},
            {ScenarioAction::Tick, 1, -1, "RUNNING -> WAITING",
             "After one CPU unit, the process requests disk I/O."},
            {ScenarioAction::Tick, 1, -1, "WAITING stays WAITING",
             "The disk operation is still in progress; the process cannot use the CPU."},
            {ScenarioAction::Tick, 1, -1, "WAITING -> READY",
             "The disk operation completes, so the process joins the Ready Queue."},
            {ScenarioAction::Tick, 1, -1, "READY -> RUNNING",
             "The scheduler dispatches the process again."},
            {ScenarioAction::Tick, 1, -1, "RUNNING continues",
             "The process still has one CPU unit left."},
            {ScenarioAction::Tick, 1, -1, "RUNNING -> TERMINATED",
             "The process uses its last CPU unit and finishes."}
        }
    };
}
