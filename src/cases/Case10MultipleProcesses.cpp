#include "Scenario.h"

ScenarioDefinition makeCase10MultipleProcesses()
{
    return {
        "Case 10 - Multiple processes",
        "Watch P1, P2 and P3 share the CPU. P1 requests I/O while Round Robin manages the queue.",
        SchedulingAlgorithm::RoundRobin,
        2,
        {
            {"P1 - disk job", 4, 1, 2},
            {"P2 - editor", 3, 0, 0},
            {"P3 - music", 2, 0, 0}
        },
        {
            {ScenarioAction::Admit, 1, -1, "NEW -> READY",
             "P1 enters the Ready Queue first."},
            {ScenarioAction::Admit, 2, -1, "NEW -> READY",
             "P2 joins the back of the Ready Queue."},
            {ScenarioAction::Admit, 3, -1, "NEW -> READY",
             "P3 joins behind P1 and P2."},
            {ScenarioAction::Schedule, 1, -1, "READY -> RUNNING",
             "Round Robin gives the CPU to the process at the front."},
            {ScenarioAction::Tick, 1, -1, "RUNNING -> WAITING",
             "P1 requests disk I/O and gives up the CPU."},
            {ScenarioAction::Tick, 2, -1, "P2 uses the CPU",
             "With P1 waiting, the scheduler runs the next ready process."},
            {ScenarioAction::Tick, 2, -1, "P2 -> READY (quantum expired)",
             "P2 used its quantum and moves to the back of the Ready Queue."},
            {ScenarioAction::Tick, 3, -1, "P3 uses the CPU",
             "P3 is now at the front of the Ready Queue."},
            {ScenarioAction::Tick, 3, -1, "P3 -> TERMINATED",
             "P3 has completed its CPU burst."},
            {ScenarioAction::Tick, 2, -1, "P2 -> TERMINATED",
             "P2 gets another turn and completes its remaining work."},
            {ScenarioAction::Tick, 1, -1, "P1 returns from I/O and runs",
             "P1's I/O finished; it rejoined READY before receiving the CPU."},
            {ScenarioAction::Tick, 1, -1, "P1 continues running",
             "P1 uses another CPU unit."},
            {ScenarioAction::Tick, 1, -1, "P1 -> TERMINATED",
             "P1 finishes its remaining CPU work."}
        }
    };
}
