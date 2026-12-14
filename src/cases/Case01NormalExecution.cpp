#include "Scenario.h"

ScenarioDefinition makeCase01NormalExecution()
{
    return {
        "Case 1 - Normal execution",
        "Follow one process from creation to successful completion.",
        SchedulingAlgorithm::FCFS,
        2,
        {{"Short job", 1, 0, 0}},
        {
            {ScenarioAction::Admit, 1, -1, "NEW -> READY",
             "The operating system admits the created process."},
            {ScenarioAction::Schedule, 1, -1, "READY -> RUNNING",
             "The scheduler selects the only process in the Ready Queue."},
            {ScenarioAction::Tick, 1, -1, "RUNNING -> TERMINATED",
             "The process used its final CPU time unit."}
        }
    };
}
