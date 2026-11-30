#include "TransactionHistory.h"

TransactionHistory::TransactionHistory()
{
	nextNumber = 1;
	createdCount = 0;
	undoneCount = 0;
	revenue = 0;
}

TransactionHistory::~TransactionHistory()
{
	Transaction* t;
	while (history.pop(t))
		delete t;
}

void TransactionHistory::commit(Transaction* t, int finishTime)
{
	t->setNumber(nextNumber);
	nextNumber++;
	t->setFinishTime(finishTime);

	revenue += t->getBillTotal();
	createdCount++;
	history.push(t);
}

Transaction* TransactionHistory::undoLast()
{
	Transaction* t;
	if (!history.pop(t))
		return nullptr;

	revenue -= t->getBillTotal();
	undoneCount++;
	return t;
}

Transaction* TransactionHistory::peekLast() const
{
	Transaction* t;
	if (!history.peek(t))
		return nullptr;
	return t;
}

bool TransactionHistory::isEmpty() const { return history.isEmpty(); }
int TransactionHistory::getSize() const { return history.getSize(); }
int TransactionHistory::getCreatedCount() const { return createdCount; }
int TransactionHistory::getUndoneCount() const { return undoneCount; }
int TransactionHistory::getRevenue() const { return revenue; }