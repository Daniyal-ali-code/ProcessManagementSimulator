#include "Scenario.h"

ScenarioDefinition makeCase03CpuPreemption()
{
    return {
        "Case 3 - CPU preemption",
        "Round Robin moves a process to the back of the Ready Queue when its time quantum expires.",
        SchedulingAlgorithm::RoundRobin,
        2,
        {{"Long job", 4, 0, 0}, {"Short job", 2, 0, 0}},
        {
            {ScenarioAction::Admit, 1, -1, "NEW -> READY",
             "The first process joins the Ready Queue."},
            {ScenarioAction::Admit, 2, -1, "NEW -> READY",
             "The second process joins behind the first."},
            {ScenarioAction::Schedule, 1, -1, "READY -> RUNNING",
             "Round Robin selects the process at the front of the queue."},
            {ScenarioAction::Tick, 1, -1, "RUNNING continues",
             "The process has used one of its two quantum units."},
            {ScenarioAction::Tick, 1, -1, "RUNNING -> READY",
             "Its quantum expired and another process is ready, so it moves to the back of the queue."},
            {ScenarioAction::Schedule, 2, -1, "READY -> RUNNING",
             "The next process at the front of the Ready Queue receives the CPU."}
        }
    };
}
