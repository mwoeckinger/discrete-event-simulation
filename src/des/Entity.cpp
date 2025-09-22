#include "Entity.h"
#include "Simulator.h"
#include <iostream>

/** Entity Constructor */
Entity::Entity(Simulator& simulation, int cap, int maxCons)
    : sim(simulation), buffer(0), capacity(cap), productsConsumed(0), maxConsumed(maxCons),
      productsProduced(0), gen(std::random_device{}()), distTime(1, 500) {}

bool Entity::is_full() const { return buffer >= capacity; }

bool Entity::is_empty() const { return buffer == 0; }

int Entity::get_products_consumed() const { return productsConsumed; }

int Entity::get_max_consumed() const { return maxConsumed; }

int Entity::get_buffer() const { return buffer; }

int Entity::get_next_time() { return sim.get_current_time() + distTime(gen); }

int Entity::get_random_amount() { return distAmount(gen); }

void Entity::produce(int amount) {
    for (int i = 0; i < amount && !is_full(); i++) {
        buffer++;
        productsProduced++;
    }
    std::cout << "Time " << sim.get_current_time() << ": Produced " << amount
              << ", buffer = " << buffer << "/" << capacity << "\n";
}

void Entity::consume(int amount) {
    for (int i = 0; i < amount && !is_empty() && get_products_consumed() < get_max_consumed(); i++) {
        buffer--;
        productsConsumed++;
    }
    std::cout << "Time " << sim.get_current_time() << ": Consumed " << amount
              << ", buffer = " << buffer << "/" << capacity
              << " ConsumedItems: " << productsConsumed << "/" << maxConsumed << "\n";
}


/*Events*/
ConsumerEvent::ConsumerEvent(int t, Simulator& simulator, Entity& ent)
    : Event(t, simulator), entity(ent), sim(simulator) {}

void ConsumerEvent::execute() {
    if (!entity.is_empty()) {
        entity.consume(entity.get_random_amount());
    }

    if (entity.get_products_consumed() < entity.get_max_consumed()) {
        sim.add_event(std::make_unique<ConsumerEvent>(entity.get_next_time(), sim, entity));
    } else {
        sim.stop();
    }
}

ProducerEvent::ProducerEvent(int t, Simulator& simulator, Entity& ent)
    : Event(t, simulator), entity(ent), sim(simulator) {}

void ProducerEvent::execute() {
    if (!entity.is_full()) {
        entity.produce(entity.get_random_amount());
    }
    sim.add_event(std::make_unique<ProducerEvent>(entity.get_next_time(), sim, entity));
}
