#include "Transaction.h"

Transaction::Transaction(int custID, Customer* custPtr, int counterNo)
{
	number = 0;
	customerID = custID;
	customer = custPtr;
	counterNumber = counterNo;
	finishTime = -1;
	billTotal = 0;
}

void Transaction::addLine(int productID, int Qty, int unitPrice)
{
	if (Qty <= 0 || unitPrice < 0)
		return;
	SaleLine line(productID, Qty, unitPrice);
	lines.append(line);
	billTotal += line.lineTotal();
}

void Transaction::setNumber(int n) { number = n; }
void Transaction::setFinishTime(int t) { finishTime = t; }

int Transaction::getNumber() const { return number; }
int Transaction::getCustomerID() const { return customerID; }
Customer* Transaction::getCustomer() const { return customer; }
int Transaction::getCounterNumber() const { return counterNumber; }
int Transaction::getFinishTime() const { return finishTime; }
int Transaction::getBillTotal() const { return billTotal; }
int Transaction::getLineCount() const { return lines.getSize(); }

const DoublyLinkedList<SaleLine>::Node* Transaction::getFirstLine() const
{
	return lines.getHead();
}