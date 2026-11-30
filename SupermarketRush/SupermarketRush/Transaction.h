#pragma once

#ifndef TRANSACTION_
#define TRANSACTION_

#include "DoublyLinkedList.h"
#include "SaleLine.h"

class Customer; // Yehya (it's a class till i include from Customer.h file)

class Transaction
{
private:
	int number;
	int customerID;
	Customer* customer;
	int counterNumber;
	int finishTime;
	int billTotal;
	DoublyLinkedList<SaleLine> lines;

public:
	Transaction(int custID, Customer* custPtr, int counterNo);

	void addLine(int productID, int Qty, int unitPrice);

	// setters
	void setNumber(int n);
	void setFinishTime(int t);

	// getters
	int getNumber() const;
	int getCustomerID() const;
	Customer* getCustomer() const;
	int getCounterNumber() const;
	int getFinishTime() const;
	int getBillTotal() const;
	int getLineCount() const;

	const DoublyLinkedList<SaleLine>::Node* getFirstLine() const;
};

#endif