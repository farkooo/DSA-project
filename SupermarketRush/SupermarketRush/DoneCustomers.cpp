#include "DoneCustomers.h"
#include <iostream>

DoneCustomers::DoneCustomers() {}

void DoneCustomers::add(Customer* c)
{
	if (c != nullptr)
		customers.append(c);
}

int DoneCustomers::getCount() const { return customers.getSize(); }
const DoublyLinkedList<Customer*>::Node* DoneCustomers::getHead() const { return customers.getHead(); }

bool DoneCustomers::shouldSwap(Customer* first, Customer* second) const
{
	if (first->getFinishTime() != second->getFinishTime())
		return first->getFinishTime() > second->getFinishTime();
	if (first->getAcceptedItems() != second->getAcceptedItems())
		return first->getAcceptedItems() > second->getAcceptedItems();
	return first->getId() > second->getId();
}

void DoneCustomers::writeLines(std::ostream& output)
{
	// bubble sort
	bool swapped = true;
	while (swapped)
	{
		swapped = false;
		DoublyLinkedList<Customer*>::Node* current = customers.getHead();
		while (current != nullptr && current->next != nullptr)
		{
			if (shouldSwap(current->value, current->next->value))
			{
				Customer* temp = current->value;
				current->value = current->next->value;
				current->next->value = temp;
				swapped = true;
			}
			current = current->next;
		}
	}

	const DoublyLinkedList<Customer*>::Node* current = customers.getHead();
	while (current != nullptr)
	{
		Customer* customer = current->value;
		if (customer != nullptr)
		{
			output << customer->getFinishTime() << " "
				<< customer->getId() << " "
				<< customer->getCheckInTime() << " "
				<< customer->getWaitTime() << " "
				<< customer->getServiceTime() << " "
				<< customer->getAcceptedItems() << " "
				<< customer->getBillTotal() << " "
				<< (customer->getIsUndone() ? "UNDONE" : "OK") << "\n";
		}
		current = current->next;
	}
}
