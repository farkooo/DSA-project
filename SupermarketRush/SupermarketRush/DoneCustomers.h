#pragma once

#ifndef DONE_CUSTOMERS_
#define DONE_CUSTOMERS_

#include "DoublyLinkedList.h"
#include "Customer.h"

class DoneCustomers
{
private:
	DoublyLinkedList<Customer*> customers;

public:
	DoneCustomers();

	// add a customer to the customers list
	void add(Customer* c);

	// getters
	int getCount() const;
	const DoublyLinkedList<Customer*>::Node* getHead() const;
};

#endif