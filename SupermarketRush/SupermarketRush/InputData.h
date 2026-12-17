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
    int* distances = nullptr;
    ProductCatalogue catalogue;
    Queue<Event*> events;

public:
    InputData(int counterCount, int pay, int bag, int pe, int ps, int autoE)
        : simulation(counterCount, pay, bag, pe, ps, autoE) {}

    InputData(const InputData&) = delete;
    InputData& operator=(const InputData&) = delete;

    const int* getDistances() const { return distances; }
    void allocateDistances(int n) { distances = new int[size_t(n) * n]; }
    void setDistance(size_t i, int value) { distances[i] = value; }

    ~InputData() {
        delete[] distances;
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
