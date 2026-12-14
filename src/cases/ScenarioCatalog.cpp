#include "Scenario.h"

ScenarioDefinition makeCase01NormalExecution();
ScenarioDefinition makeCase02IoOperation();
ScenarioDefinition makeCase03CpuPreemption();
ScenarioDefinition makeCase04IoCompletion();
ScenarioDefinition makeCase05ReadySuspension();
ScenarioDefinition makeCase06BlockedSuspension();
ScenarioDefinition makeCase07EventDuringSuspension();
ScenarioDefinition makeCase08ResumeProcess();
ScenarioDefinition makeCase09ProcessTermination();
ScenarioDefinition makeCase10MultipleProcesses();

QVector<ScenarioDefinition> scenarioCatalog()
{
    return {
        makeCase01NormalExecution(),
        makeCase02IoOperation(),
        makeCase03CpuPreemption(),
        makeCase04IoCompletion(),
        makeCase05ReadySuspension(),
        makeCase06BlockedSuspension(),
        makeCase07EventDuringSuspension(),
        makeCase08ResumeProcess(),
        makeCase09ProcessTermination(),
        makeCase10MultipleProcesses()
    };
}
