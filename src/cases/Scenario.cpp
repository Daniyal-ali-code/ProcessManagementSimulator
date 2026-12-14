#include "Scenario.h"

#include "../SimulationEngine.h"

bool executeScenarioStep(const ScenarioStep &step, int pid,
                         ProcessManager &manager, SimulationEngine &engine)
{
    switch (step.action) {
    case ScenarioAction::Admit:
        return manager.admit(pid);
    case ScenarioAction::Schedule:
        return engine.scheduleNext();
    case ScenarioAction::Tick:
        engine.tick();
        return true;
    case ScenarioAction::Block:
        return manager.block(pid, step.waitTicks, step.reason);
    case ScenarioAction::Unblock:
        return manager.unblock(pid, step.reason);
    case ScenarioAction::Suspend:
        return manager.suspend(pid);
    case ScenarioAction::Resume:
        return manager.resumeSuspended(pid);
    case ScenarioAction::Terminate:
        return manager.terminate(pid);
    }

    return false;
}
