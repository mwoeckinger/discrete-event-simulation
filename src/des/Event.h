#ifndef UE2_NEW_EVENT_H
#define UE2_NEW_EVENT_H
#include <memory>
class Simulator;
/**
 * Base class for all events that can be scheduled in the simulator.
 */
class Event {
protected:
    int timestamp;
    Simulator &sim;
public:
    explicit Event(int t, Simulator& sim) : timestamp(t), sim(sim)  {}
    virtual ~Event() = default;

    [[nodiscard]] bool operator>(const Event& other) const {
        return timestamp > other.timestamp;
    }

    [[nodiscard]] int get_time() const { return timestamp; }

    virtual void execute() = 0;
};


#endif //UE2_NEW_EVENT_H