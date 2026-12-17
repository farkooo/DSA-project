#pragma once

#ifndef DONE_CUSTOMERS_
#define DONE_CUSTOMERS_

#include "DoublyLinkedList.h"
#include "Customer.h"
#include <iostream>

class DoneCustomers
{
private:
	DoublyLinkedList<Customer*> customers;

public:
	DoneCustomers();

	// add a customer to the customers list
	void add(Customer* c);

	// Yousef: write these customer lines to the output file.
	void writeLines(std::ostream& output);

	// getters
	int getCount() const;
	const DoublyLinkedList<Customer*>::Node* getHead() const;

private:
	bool shouldSwap(Customer* first, Customer* second) const;
};

#endif