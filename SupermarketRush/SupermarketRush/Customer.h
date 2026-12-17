#pragma once
#include "CartLine.h"
#include "DoublyLinkedList.h"

enum class CustomerType
{
    Regular,
    Express
};

enum class CustomerStatus
{
    Waiting,
    InService,
    Done,
    Unserved,
    Left
};

class Customer
{
private:
    int id;
    CustomerType type;
    int checkInTime;
    int waitTime;
    int serviceTime;
    int finishTime;
    int totalRequestedItems;
    int acceptedItems;
    int billTotal;
    CustomerStatus status;
    bool isAutoEscalated;
    bool isUndone;
    int assignedCounterId;

    DoublyLinkedList<CartLine> cart;

public:
    Customer(int customerId, CustomerType customerType, int arrivalTime);

    Customer(const Customer&) = delete;
    Customer& operator=(const Customer&) = delete;

    void addCartLine(int productId, int quantity);
    const DoublyLinkedList<CartLine>& getCart() const;

    int getPriorityScore() const;

    int getId() const;
    CustomerType getType() const;
    int getCheckInTime() const;
    int getWaitTime() const;
    int getServiceTime() const;
    int getFinishTime() const;
    int getTotalRequestedItems() const;
    int getAcceptedItems() const;
    int getBillTotal() const;
    CustomerStatus getStatus() const;
    bool getIsAutoEscalated() const;
    bool getIsUndone() const;
    int getAssignedCounterId() const;

    void setType(CustomerType newType);
    void setWaitTime(int wt);
    void setServiceTime(int st);
    void setFinishTime(int ft);
    void setAcceptedItems(int items);
    void setBillTotal(int total);
    void setStatus(CustomerStatus newStatus);
    void setIsAutoEscalated(bool flag);
    void setIsUndone(bool flag);
    void setAssignedCounterId(int counterId);
    void addWaitTime(int extraWait);
};