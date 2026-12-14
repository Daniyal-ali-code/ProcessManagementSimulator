#include "Scenario.h"

ScenarioDefinition makeCase08ResumeProcess()
{
    return {
        "Case 8 - Resume a process",
        "A ready-suspended process must return to READY before the CPU can run it.",
        SchedulingAlgorithm::FCFS,
        2,
        {{"Resumed process", 3, 0, 0}},
        {
            {ScenarioAction::Admit, 1, -1, "NEW -> READY",
             "The process first becomes ready."},
            {ScenarioAction::Suspend, 1, -1, "READY -> READY SUSPENDED",
             "The ready process is moved out of memory."},
            {ScenarioAction::Resume, 1, -1, "READY SUSPENDED -> READY",
             "Resuming returns the process to the Ready Queue."},
            {ScenarioAction::Schedule, 1, -1, "READY -> RUNNING",
             "Only after returning to READY can the scheduler dispatch it."},
            {ScenarioAction::Tick, 1, -1, "RUNNING continues",
             "The process has two CPU units left."},
            {ScenarioAction::Tick, 1, -1, "RUNNING continues",
             "The process has one CPU unit left."},
            {ScenarioAction::Tick, 1, -1, "RUNNING -> TERMINATED",
             "The process uses its final CPU unit and finishes."}
        }
    };
}
