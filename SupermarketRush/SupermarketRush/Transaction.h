#pragma once

#ifndef TRANSACTION_
#define TRANSACTION_

#include "DoublyLinkedList.h"
#include "SaleLine.h"
#include "Customer.h"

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

	void setNumber(int n);
	void setFinishTime(int t);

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