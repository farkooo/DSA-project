#include "Customer.h"

Customer::Customer(int customerId, CustomerType customerType, int arrivalTime)
    : id(customerId),
    type(customerType),
    checkInTime(arrivalTime),
    waitTime(0),
    serviceTime(0),
    finishTime(0),
    totalRequestedItems(0),
    acceptedItems(0),
    billTotal(0),
    status(CustomerStatus::Waiting),
    isAutoEscalated(false),
    isUndone(false),
    assignedCounterId(-1)
{
}

void Customer::addCartLine(int productId, int quantity)
{
    if (quantity <= 0)
        return;

    cart.append(CartLine(productId, quantity));
    totalRequestedItems += quantity;
}

const DoublyLinkedList<CartLine>& Customer::getCart() const
{
    return cart;
}

int Customer::getPriorityScore() const
{
    return (2 * checkInTime) + totalRequestedItems;
}

int Customer::getId() const { return id; }
CustomerType Customer::getType() const { return type; }
int Customer::getCheckInTime() const { return checkInTime; }
int Customer::getWaitTime() const { return waitTime; }
int Customer::getServiceTime() const { return serviceTime; }
int Customer::getFinishTime() const { return finishTime; }
int Customer::getTotalRequestedItems() const { return totalRequestedItems; }
int Customer::getAcceptedItems() const { return acceptedItems; }
int Customer::getBillTotal() const { return billTotal; }
CustomerStatus Customer::getStatus() const { return status; }
bool Customer::getIsAutoEscalated() const { return isAutoEscalated; }
bool Customer::getIsUndone() const { return isUndone; }
int Customer::getAssignedCounterId() const { return assignedCounterId; }

void Customer::setType(CustomerType newType) { type = newType; }
void Customer::setWaitTime(int wt) { waitTime = wt; }
void Customer::setServiceTime(int st) { serviceTime = st; }
void Customer::setFinishTime(int ft) { finishTime = ft; }
void Customer::setAcceptedItems(int items) { acceptedItems = items; }
void Customer::setBillTotal(int total) { billTotal = total; }
void Customer::setStatus(CustomerStatus newStatus) { status = newStatus; }
void Customer::setIsAutoEscalated(bool flag) { isAutoEscalated = flag; }
void Customer::setIsUndone(bool flag) { isUndone = flag; }
void Customer::setAssignedCounterId(int counterId) { assignedCounterId = counterId; }
void Customer::addWaitTime(int extraWait) { waitTime += extraWait; }