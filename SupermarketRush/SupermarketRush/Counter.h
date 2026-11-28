#pragma once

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
};