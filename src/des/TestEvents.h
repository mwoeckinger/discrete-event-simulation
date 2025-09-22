#ifndef TESTEVENTS_H
#define TESTEVENTS_H

#include "Event.h"
#include "Simulator.h"
#include <iostream>

inline int eventsScheduled = 0;

/**
 * SingleEvent führt eine einfache Aktion aus und erzeugt KEIN neues Event.
 */
class SingleEvent : public Event {
public:
    explicit SingleEvent(int t, Simulator& simulator)
        : Event(t, simulator) {}

    void execute() override {
        std::cout << "Time " << sim.get_current_time() << ": SingleEvent executed.\n";
    }
};

/**
 * VariableEvent kann ein weiteres Event speichern und es nach der eigenen Ausführung einplanen.
 */
class VariableEvent : public Event {
    std::unique_ptr<Event> nextEvent;

    void scheduleNextEvent() {
        if (nextEvent) {
            sim.add_event(std::move(nextEvent));
        }
    }

public:
    explicit VariableEvent(int t, Simulator& simulator, std::unique_ptr<Event> next = nullptr)
        : Event(t, simulator), nextEvent(std::move(next)) {}

    void execute() override {
        std::cout << "Time " << sim.get_current_time() << ": VariableEvent executed.\n";
        scheduleNextEvent();
    }
};

/**
 * SchedulingEvent plant ein konkretes neues Event ein.
 */
class SchedulingEvent : public Event {
public:
    explicit SchedulingEvent(int t, Simulator& simulator)
        : Event(t, simulator) {}

    void execute() override {
        std::cout << "Time " << sim.get_current_time() << ": SchedulingEvent executed. " << "\n";
        eventsScheduled++;

        if (eventsScheduled < 5) {
            std::cout << "...SchedulingEvent schedules a new SchedulingEvent.\n";
            sim.add_event(std::make_unique<SchedulingEvent>(sim.get_current_time() + 5, sim));
        }
    }
};

#endif // TESTEVENTS_H
