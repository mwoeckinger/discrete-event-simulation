#ifndef SIMULATOR_H
#define SIMULATOR_H
#include <queue>
#include <iostream>
#include "Event.h"
class Event;
/**
 * The Simulator class is responsible for managing the simulation time and the event queue.
 * It provides methods to pause, resume, and stop the simulation. The run method executes the simulation
 * until it is paused or stopped by certain conditions.
 */
class Simulator {
  struct EventComp {
    bool operator()(const std::unique_ptr<Event>& a, const std::unique_ptr<Event>& b) const {
      return *a > *b;
    }
  };

  std::priority_queue<std::unique_ptr<Event>, std::vector<std::unique_ptr<Event>>, EventComp> eq;

  bool paused{false};
  bool stopped{false};
  int currentTime{0};

public:

  void pause() {paused = true; std::cout << "Simulation paused\n";}
  void stop() {stopped = true; std::cout << "Simulation stopped\n";}
  void resume() {paused = false; std::cout << "Simulation resumed\n";}

  [[nodiscard]] bool is_paused() const {return paused;}
  [[nodiscard]] bool is_stopped() const {return stopped;}
  [[nodiscard]] int get_current_time() const {return currentTime;}

  void add_event(std::unique_ptr<Event> event) {
    if (event) {
      eq.push(std::move(event));
    } else {
      std::cerr << "Error: null event!\n";
    }
  }

  void run() {
    while (!is_paused() && !is_stopped()) {
      step();
    }
  }

  void step() {
    if (!eq.empty()) {
      currentTime = eq.top()->get_time();
      eq.top()->execute();
      eq.pop();
    } else {
      std::cout << "Queue empty\n";
      stop();
    }
  }
};

#endif //SIMULATOR_H