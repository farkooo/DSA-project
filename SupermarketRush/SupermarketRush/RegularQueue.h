#pragma once
#include "DoublyLinkedList.h"
#include "Customer.h"

class RegularQueue
{
private:
    DoublyLinkedList<Customer*> list;

public:
    RegularQueue() = default;

    RegularQueue(const RegularQueue&) = delete;
    RegularQueue& operator=(const RegularQueue&) = delete;

    void enqueue(Customer* customer)
    {
        if (customer == nullptr)
            return;
        list.append(customer);
    }

  
    Customer* peek() const
    {
        if (list.isEmpty())
            return nullptr;
        return list.getHead()->value;
    }

    Customer* dequeue()
    {
        if (list.isEmpty())
            return nullptr;

        DoublyLinkedList<Customer*>::Node* frontNode = list.getHead();
        Customer* frontCustomer = frontNode->value;
        list.remove(frontNode);
        return frontCustomer;
    }

    Customer* removeBack()
    {
        if (list.isEmpty())
            return nullptr;

        DoublyLinkedList<Customer*>::Node* backNode = list.getTail();
        Customer* backCustomer = backNode->value;
        list.remove(backNode);
        return backCustomer;
    }

    
    bool removeById(int customerId)
    {
        DoublyLinkedList<Customer*>::Node* current = list.getHead();
        while (current != nullptr)
        {
            if (current->value != nullptr && current->value->getId() == customerId)
            {
                list.remove(current);
                return true;
            }
            current = current->next;
        }
        return false;
    }

    bool removeCustomer(Customer* target)
    {
        if (target == nullptr)
            return false;
        return removeById(target->getId());
    }

    bool isEmpty() const { return list.isEmpty(); }
    int getSize() const { return list.getSize(); }

    const DoublyLinkedList<Customer*>::Node* getHead() const
    {
        return list.getHead();
    }
};
