#pragma once
#include "Customer.h"
#include "RegularQueue.h"
#include "PriorityQueue.h"

class CustomerQueueManager
{
private:
    RegularQueue* regularQueues;
    int numRegularCounters;
    PriorityQueue<Customer*> expressQueue;

    bool isValidCounter(int counterId) const
    {
        return counterId >= 0 && counterId < numRegularCounters;
    }

public:
    CustomerQueueManager(int regularCounterCount)
        : numRegularCounters(regularCounterCount)
    {
        if (numRegularCounters > 0)
            regularQueues = new RegularQueue[numRegularCounters];
        else
            regularQueues = nullptr;
    }

    CustomerQueueManager(const CustomerQueueManager&) = delete;
    CustomerQueueManager& operator=(const CustomerQueueManager&) = delete;

    ~CustomerQueueManager()
    {
        delete[] regularQueues;
    }

    // 1. enqueueRegular
    bool enqueueRegular(int counterId, Customer* c)
    {
        if (!isValidCounter(counterId) || c == nullptr)
            return false;

        regularQueues[counterId].enqueue(c);
        return true;
    }

    // 2. getRegularCount
    int getRegularCount(int counterId) const
    {
        if (!isValidCounter(counterId))
            return 0;

        return regularQueues[counterId].getSize();
    }

    // 3. popRegular
    Customer* popRegular(int counterId)
    {
        if (!isValidCounter(counterId) || regularQueues[counterId].isEmpty())
            return nullptr;

        return regularQueues[counterId].dequeue();
    }

    // 4. enqueueExpress
    bool enqueueExpress(Customer* c)
    {
        if (c == nullptr)
            return false;

        expressQueue.enqueue(c);
        return true;
    }

    // 5. popExpress
    Customer* popExpress()
    {
        return expressQueue.dequeue();
    }

    // 6. hasWaitingCustomers
    bool hasWaitingCustomers() const
    {
        if (!expressQueue.isEmpty())
            return true;

        for (int i = 0; i < numRegularCounters; ++i)
        {
            if (!regularQueues[i].isEmpty())
                return true;
        }
        return false;
    }

    // 7. autoEscalate
    int autoEscalate(int time, int autoE)
    {
        int movedCount = 0;

        for (int i = 0; i < numRegularCounters; ++i)
        {
            const DoublyLinkedList<Customer*>::Node* curr = regularQueues[i].getHead();
            while (curr != nullptr)
            {
                const DoublyLinkedList<Customer*>::Node* nextNode = curr->next;
                Customer* c = curr->value;

                if (c != nullptr && (time - c->getCheckInTime() > autoE))
                {
                    regularQueues[i].removeById(c->getId());
                    c->setType(CustomerType::Express);
                    c->setIsAutoEscalated(true);
                    expressQueue.enqueue(c);
                    movedCount++;
                }
                curr = nextNode;
            }
        }
        return movedCount;
    }

    // Leave (L) handler: only removes waiting customers
    bool handleLeave(int customerId)
    {
        for (int i = 0; i < numRegularCounters; ++i)
        {
            if (regularQueues[i].removeById(customerId))
                return true;
        }
        return expressQueue.removeById(customerId);
    }

    // Urgent (U) handler: moves waiting Regular customer to Express
    bool handleUrgent(int customerId)
    {
        for (int i = 0; i < numRegularCounters; ++i)
        {
            const DoublyLinkedList<Customer*>::Node* curr = regularQueues[i].getHead();
            while (curr != nullptr)
            {
                Customer* c = curr->value;
                if (c != nullptr && c->getId() == customerId)
                {
                    regularQueues[i].removeById(customerId);
                    c->setType(CustomerType::Express);
                    expressQueue.enqueue(c);
                    return true;
                }
                curr = curr->next;
            }
        }
        return false;
    }

    // Smart Lane Switching
    int trySmartLaneSwitch(int currentCounterId, int maxDist = 2, int switchThreshold = 2, int walkPerLane = 1)
    {
        if (!isValidCounter(currentCounterId))
            return 0;

        int currentLen = getRegularCount(currentCounterId);
        if (currentLen <= 1)
            return 0; // Never switch the person at the very front

        int bestCounter = -1;
        int bestLen = currentLen;
        int bestDist = maxDist + 1;

        for (int j = 0; j < numRegularCounters; ++j)
        {
            if (j == currentCounterId)
                continue;

            int dist = (j > currentCounterId) ? (j - currentCounterId) : (currentCounterId - j);
            if (dist > maxDist)
                continue;

            int targetLen = getRegularCount(j);
            if (currentLen - targetLen >= switchThreshold)
            {
                if (targetLen < bestLen || (targetLen == bestLen && dist < bestDist))
                {
                    bestLen = targetLen;
                    bestDist = dist;
                    bestCounter = j;
                }
            }
        }

        if (bestCounter != -1)
        {
            Customer* c = regularQueues[currentCounterId].removeBack();
            if (c != nullptr)
            {
                int walkTime = bestDist * walkPerLane;
                c->addWaitTime(walkTime);
                regularQueues[bestCounter].enqueue(c);
                return 1;
            }
        }
        return 0;
    }
};