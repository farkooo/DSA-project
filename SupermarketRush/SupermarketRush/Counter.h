#pragma once
#include "RegularQueue.h"
class Customer;

enum class CounterType
{
    Express,
    Standard
};

enum class CounterState
{
    Closed,
    Free,
    Busy,
    OnBreak
};
class Counter
{
private:
    int id;
    CounterType type;
    int openTime;
    int breakAfter;
    int breakDuration;
    RegularQueue regularQueue;
    bool reservedForWalk = false;

    CounterState state;
    int servedSinceLastBreak;
    int finishTime;
    int breakEndTime;
    Customer* currentCustomer;
public:
    Counter(int counterId, CounterType counterType,
        int openingTime, int customersBeforeBreak,
        int breakLength)
        : id(counterId),
        type(counterType),
        openTime(openingTime),
        breakAfter(customersBeforeBreak),
        breakDuration(breakLength),
        state(CounterState::Closed),
        servedSinceLastBreak(0),
        finishTime(-1),
        breakEndTime(-1),
        currentCustomer(nullptr)
    {
    }
    int getId() const { return id; }
    CounterType getType() const { return type; }
    int getOpenTime() const { return openTime; }
    int getBreakAfter() const { return breakAfter; }
    int getBreakDuration() const { return breakDuration; }

    CounterState getState() const { return state; }
    int getServedSinceLastBreak() const { return servedSinceLastBreak; }
    int getFinishTime() const { return finishTime; }
    int getBreakEndTime() const { return breakEndTime; }
    Customer* getCurrentCustomer() const { return currentCustomer; }
    bool openIfDue(int currentTime)
    {
        if (state == CounterState::Closed &&
            currentTime >= openTime)
        {
            state = CounterState::Free;
            return true;
        }

        return false;
    }
    bool endBreakIfDue(int currentTime)
    {
        if (state == CounterState::OnBreak &&
            currentTime >= breakEndTime)
        {
            state = CounterState::Free;
            breakEndTime = -1;
            servedSinceLastBreak = 0;
            return true;
        }

        return false;
    }
    void reserveForWalk(bool reserved) { reservedForWalk = reserved; }
    bool isAvailable() const
    {
        return state == CounterState::Free && !reservedForWalk;
    }
    bool startService(Customer* customer,
        int currentTime,
        int serviceDuration)
    {
        if (!isAvailable() || customer == nullptr ||
            serviceDuration <= 0)
        {
            return false;
        }

        currentCustomer = customer;
        finishTime = currentTime + serviceDuration;
        state = CounterState::Busy;

        return true;
    }
    bool isServiceFinished(int currentTime) const
    {
        return state == CounterState::Busy &&
            currentTime >= finishTime;
    }
    Customer* finishService()
    {
        if (state != CounterState::Busy)
            return nullptr;

        Customer* finishedCustomer = currentCustomer;

        currentCustomer = nullptr;
        finishTime = -1;
        state = CounterState::Free;
        ++servedSinceLastBreak;

        return finishedCustomer;
    }
    bool startBreakIfDue(int currentTime)
    {
        if (state != CounterState::Free ||
            servedSinceLastBreak < breakAfter)
        {
            return false;
        }

        state = CounterState::OnBreak;
        breakEndTime = currentTime + breakDuration;

        return true;
    }
    RegularQueue& getRegularQueue()
    {
        return regularQueue;
    }

    const RegularQueue& getRegularQueue() const
    {
        return regularQueue;
    }
    int getLoad() const
    {
        int load = regularQueue.getSize();

        if (reservedForWalk || state == CounterState::Busy ||
            state == CounterState::OnBreak)
        {
            ++load;
        }

        return load;
    }
};
