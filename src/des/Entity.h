#ifndef ENTITY_H
#define ENTITY_H

#include <random>
#include "Event.h"

/** Entity class represents the problem-domain. In this case a buffer that can be incremented
 * and decremented by Producer and Consumer events. The buffer has a capacity and a
 * maximum number of products that can be consumed.  */
class Entity {
    Simulator& sim;
    int buffer;
    int capacity;
    int productsConsumed;
    int maxConsumed;
    int productsProduced;
    std::mt19937 gen;
    std::uniform_int_distribution<int> distTime;
    std::uniform_int_distribution<int> distAmount{1, 3};

public:
    Entity(Simulator& simulation, int cap, int maxCons);

    [[nodiscard]] bool is_full() const;
    [[nodiscard]] bool is_empty() const;
    [[nodiscard]] int get_products_consumed() const;
    [[nodiscard]] int get_max_consumed() const;
    [[nodiscard]] int get_buffer() const;
    int get_next_time();
    int get_random_amount();
    void produce(int amount);
    void consume(int amount);
};

/* -----------------------ConsumerEvent and ProducerEvent----------------------------
 * are the events that belong to Entity and can be scheduled in the simulator.
 * They are responsible for calling the methods on the Entity object. */

/** ConsumerEvent consumes 1 or more products from the buffer and schedules a new ConsumerEvent*/
class ConsumerEvent : public Event {
    Entity& entity;
    Simulator& sim;

public:
    ConsumerEvent(int t, Simulator& simulator, Entity& ent);
    void execute() override;
};

/** ProducerEvent produces a product and schedules a new ProducerEvent */
class ProducerEvent : public Event {
    Entity& entity;
    Simulator& sim;

public:
    ProducerEvent(int t, Simulator& simulator, Entity& ent);
    void execute() override;
};

#endif  // ENTITY_H