#include "Scenario.h"

ScenarioDefinition makeCase07EventDuringSuspension()
{
    return {
        "Case 7 - Event during suspension",
        "Let I/O finish while the process is suspended; it becomes READY SUSPENDED, not READY.",
        SchedulingAlgorithm::FCFS,
        2,
        {{"Suspended I/O job", 4, 1, 2}},
        {
            {ScenarioAction::Admit, 1, -1, "NEW -> READY",
             "The process joins the Ready Queue."},
            {ScenarioAction::Schedule, 1, -1, "READY -> RUNNING",
             "The scheduler selects the process."},
            {ScenarioAction::Tick, 1, -1, "RUNNING -> WAITING",
             "The process requests an I/O operation."},
            {ScenarioAction::Suspend, 1, -1, "WAITING -> BLOCKED SUSPENDED",
             "The blocked process is moved out of main memory."},
            {ScenarioAction::Tick, 1, -1, "BLOCKED SUSPENDED stays suspended",
             "I/O continues even though the process is outside main memory."},
            {ScenarioAction::Tick, 1, -1, "BLOCKED SUSPENDED -> READY SUSPENDED",
             "I/O completed, but the process must still be resumed into memory."},
            {ScenarioAction::Resume, 1, -1, "READY SUSPENDED -> READY",
             "The resumed process returns to the Ready Queue."},
            {ScenarioAction::Schedule, 1, -1, "READY -> RUNNING",
             "The scheduler dispatches the process after it returns to memory."},
            {ScenarioAction::Tick, 1, -1, "RUNNING continues",
             "The process has two CPU units left."},
            {ScenarioAction::Tick, 1, -1, "RUNNING continues",
             "The process has one CPU unit left."},
            {ScenarioAction::Tick, 1, -1, "RUNNING -> TERMINATED",
             "The process uses its final CPU unit and finishes."}
        }
    };
}
