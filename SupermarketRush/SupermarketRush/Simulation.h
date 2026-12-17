#pragma once
#include "Counter.h"
#include "CustomerQueueManager.h"

class Simulation
{
private:
    int currentTime;

    int paymentDuration;
    int baggingDuration;
    int expressPerItemDuration;
    int standardPerItemDuration;
    int autoEscalationTime;

    int counterCount;
    Counter** counters;
    CustomerQueueManager queueManager;

public:
    Simulation(int numberOfCounters,
        int pay, int bag,
        int pe, int ps, int autoE)
        : currentTime(0),
        paymentDuration(pay),
        baggingDuration(bag),
        expressPerItemDuration(pe),
        standardPerItemDuration(ps),
        autoEscalationTime(autoE),
        counterCount(numberOfCounters),
        counters(new Counter* [numberOfCounters] {}),
        queueManager(numberOfCounters)
    {
    }
    ~Simulation()
    {
        for (int i = 0; i < counterCount; ++i)
        {
            delete counters[i];
        }

        delete[] counters;
    }
    Simulation(const Simulation&) = delete;
    Simulation& operator=(const Simulation&) = delete;

    bool addCounter(int index, CounterType type,
        int openTime, int breakAfter,
        int breakDuration)
    {
        if (openTime < 0 || breakAfter <= 0 || breakDuration < 0)
            return false;
        if (index < 0 || index >= counterCount)
            return false;

        if (counters[index] != nullptr)
            return false;

        counters[index] = new Counter(
            index + 1, type, openTime,
            breakAfter, breakDuration
        );

        return true;
    }
    Counter* getCounter(int index) const
    {
        if (index < 0 || index >= counterCount)
            return nullptr;

        return counters[index];
    }
    int getCounterCount() const
    {
        return counterCount;
    }
    int getCurrentTime() const { return currentTime; }
    int getPaymentDuration() const { return paymentDuration; }
    int getBaggingDuration() const { return baggingDuration; }
    int getExpressPerItemDuration() const { return expressPerItemDuration; }
    int getStandardPerItemDuration() const { return standardPerItemDuration; }
    int getAutoEscalationTime() const { return autoEscalationTime; }

    CustomerQueueManager& getQueueManager() { return queueManager; }
    const CustomerQueueManager& getQueueManager() const { return queueManager; }
};