#include "DoneCustomers.h"

DoneCustomers::DoneCustomers() {}

void DoneCustomers::add(Customer* c)
{
	if (c != nullptr)
		customers.append(c);
}

int DoneCustomers::getCount() const { return customers.getSize(); }
const DoublyLinkedList<Customer*>::Node* DoneCustomers::getHead() const { return customers.getHead(); }