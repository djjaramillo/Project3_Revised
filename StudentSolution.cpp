
#include "acequia_manager.h"
#include "gate_controller.h"
#include <iostream>

void solveProblems(WaterManager& manager)
{
    GateController* ctrl = manager.getController();

    if (!ctrl) return;

    while (!manager.allResidentsSatisfied() &&
           manager.hasStepsRemaining())
    {
        int step = manager.getStepCount();

        // Open both check gates to allow water to flow
        ctrl->openGate("CHK-1");
        ctrl->openGate("CHK-2");

        // Reach 1 residents
        if (step < 16)
        {
            ctrl->openGate("TO-1A");
            ctrl->openGate("TO-1B");
            ctrl->openGate("TO-1C");
        }
        else
        {
            ctrl->closeGate("TO-1A");
            ctrl->closeGate("TO-1B");
            ctrl->closeGate("TO-1C");
        }

        // Reach 2 residents
        if (step < 24)
        {
            ctrl->openGate("TO-2A");
            ctrl->openGate("TO-2B");
        }
        else
        {
            ctrl->closeGate("TO-2A");
            ctrl->closeGate("TO-2B");
        }

        // Reach 3 resident
        ctrl->openGate("TO-3A");

        // Display simulation information
        std::cout << "Step: " << step << std::endl;
        manager.printNetworkReport();

        // Move to the next simulation step
        manager.step();
    }
}



