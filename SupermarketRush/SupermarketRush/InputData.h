#pragma once
#include "Simulation.h"
#include "ProductCatalogue.h"
#include "Queue.h"
#include "Event.h"

// Owns the loaded simulation, catalogue, and all events still in the queue.
// A caller that dequeues an event takes ownership and must delete it afterwards.
class InputData {
private:
    Simulation simulation;
    ProductCatalogue catalogue;
    Queue<Event*> events;

public:
    InputData(int counterCount, int pay, int bag, int pe, int ps, int autoE)
        : simulation(counterCount, pay, bag, pe, ps, autoE) {}

    InputData(const InputData&) = delete;
    InputData& operator=(const InputData&) = delete;

    ~InputData() {
        Event* event = nullptr;
        while (events.dequeue(event))
            delete event;
    }

    Simulation& getSimulation() { return simulation; }
    const Simulation& getSimulation() const { return simulation; }
    ProductCatalogue& getCatalogue() { return catalogue; }
    const ProductCatalogue& getCatalogue() const { return catalogue; }
    Queue<Event*>& getEvents() { return events; }
    const Queue<Event*>& getEvents() const { return events; }
};
