#include "Scenario.h"

ScenarioDefinition makeCase09ProcessTermination()
{
    return {
        "Case 9 - Successful and abnormal termination",
        "Compare a process that finishes normally with one killed before its burst is complete.",
        SchedulingAlgorithm::FCFS,
        2,
        {{"Normal finish", 1, 0, 0}, {"Killed process", 4, 0, 0}},
        {
            {ScenarioAction::Admit, 1, -1, "NEW -> READY",
             "The process that will finish normally is admitted first."},
            {ScenarioAction::Admit, 2, -1, "NEW -> READY",
             "A second process is admitted to demonstrate a user kill."},
            {ScenarioAction::Schedule, 1, -1, "READY -> RUNNING",
             "FCFS selects the first process."},
            {ScenarioAction::Tick, 1, -1, "RUNNING -> TERMINATED",
             "Its CPU burst is complete, so this is successful termination."},
            {ScenarioAction::Schedule, 2, -1, "READY -> RUNNING",
             "The next process is selected."},
            {ScenarioAction::Terminate, 2, -1, "RUNNING -> TERMINATED",
             "The user kills this process before it finishes; this is abnormal termination."}
        }
    };
}
