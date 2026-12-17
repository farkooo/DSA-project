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
    void advanceClock() { ++currentTime; }
    int getCurrentTime() const { return currentTime; }
    int getPaymentDuration() const { return paymentDuration; }
    int getBaggingDuration() const { return baggingDuration; }
    int getExpressPerItemDuration() const { return expressPerItemDuration; }
    int getStandardPerItemDuration() const { return standardPerItemDuration; }
    int getAutoEscalationTime() const { return autoEscalationTime; }
    void updateCounters(int time)
    {
        for (int i = 0; i < counterCount; ++i)
        {
            Counter* counter = counters[i];

            if (counter == nullptr)
                continue;

            counter->endBreakIfDue(time);
            counter->openIfDue(time);
        }
    }
    int calculateServiceTime(int acceptedItems,
        CounterType counterType) const
    {
        int perItemDuration;

        if (counterType == CounterType::Express)
            perItemDuration = expressPerItemDuration;
        else
            perItemDuration = standardPerItemDuration;

        return paymentDuration + baggingDuration
            + acceptedItems * perItemDuration;
    }
    bool hasInServiceCustomers() const
    {
        for (int i = 0; i < counterCount; ++i)
        {
            if (counters[i] != nullptr &&
                counters[i]->getState() == CounterState::Busy)
            {
                return true;
            }
        }

        return false;
    }
    Counter* findAvailableCounter(CounterType type) const
    {
        for (int i = 0; i < counterCount; ++i)
        {
            Counter* counter = counters[i];

            if (counter != nullptr &&
                counter->getType() == type &&
                counter->isAvailable())
            {
                return counter;
            }
        }

        return nullptr;
    }
    Counter* selectCounterForExpress() const
    {
        Counter* counter =
            findAvailableCounter(CounterType::Express);

        if (counter != nullptr)
            return counter;

        return findAvailableCounter(CounterType::Standard);
    }
    Customer* finishServiceAtCounter(int index, int time)
    {
        Counter* counter = getCounter(index);

        if (counter == nullptr ||
            !counter->isServiceFinished(time))
        {
            return nullptr;
        }

        Customer* finished = counter->finishService();

        counter->startBreakIfDue(time);

        return finished;
    }
    Counter* selectRegularCounter() const
    {
        Counter* best = nullptr;

        for (int i = 0; i < counterCount; ++i)
        {
            Counter* counter = counters[i];

            if (counter == nullptr ||
                counter->getState() == CounterState::Closed)
            {
                continue;
            }

            if (best == nullptr ||
                counter->getLoad() < best->getLoad())
            {
                best = counter;
            }
            else if (counter->getLoad() == best->getLoad())
            {
                if (counter->getType() != best->getType())
                {
                    if (counter->getType() == CounterType::Standard)
                        best = counter;
                }
                else if (counter->getId() < best->getId())
                {
                    best = counter;
                }
            }
        }

        return best;
    }

    CustomerQueueManager& getQueueManager() { return queueManager; }
    const CustomerQueueManager& getQueueManager() const { return queueManager; }
};
