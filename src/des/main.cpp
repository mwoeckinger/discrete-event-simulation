#include <iostream>
#include <sstream>

#include "Entity.h"
#include "Simulator.h"
#include "TestEvents.h"

void test_events() {
    std::cout << "Running Event Tests...\n";

    Simulator test;

    std::cout << "Testing SingleEvent...\n";
    test.add_event(std::make_unique<SingleEvent>(test.get_current_time() + 1, test));

    std::cout << "Testing VariableEvent...\n";
    test.add_event(std::make_unique<VariableEvent>(
        test.get_current_time() + 2, test,
        std::make_unique<SingleEvent>(test.get_current_time() + 3, test)
    ));

    std::cout << "Testing SchedulingEvent...\n";
    test.add_event(std::make_unique<SchedulingEvent>(test.get_current_time() + 5, test));

    test.run();
    std::cout << "**************Test completed*************\n";
}

int main() {
    std::cout << "Uebung01 - Discrete Event Simulation (DES)\n";
    test_events();
    Simulator sim;
    Entity e(sim, 10, 20);

    sim.add_event(std::make_unique<ConsumerEvent>(sim.get_current_time() + 1, sim, e));
    sim.add_event(std::make_unique<ProducerEvent>(sim.get_current_time() + 1, sim, e));

    std::string input;
    std::cout << "\n\nSimulation started. Press S for step mode, R for run mode.\n";
    std::getline(std::cin, input);

    if (input == "s" || input == "S") {
        while (!sim.is_stopped()) {
            std::cout << "Press enter for next step, R for run or S to stop ...\n";
            std::getline(std::cin, input);
            if (input == "r" || input == "R") {
                sim.run();
            } else if (input == "s" || input == "S") {
                sim.stop();
            } else {
                sim.step();
            }
        }
    } else if (input == "r" || input == "R") {
        sim.run();
    }

    std::cout << "*** Simulation beendet nach " << sim.get_current_time() << " Zeiteinheiten ***\n";
    return 0;
}
