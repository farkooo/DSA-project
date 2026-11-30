#pragma once

#ifndef TRANSACTION_HISTORY_
#define TRANSACTION_HISTORY_

#include "LinkedStack.h"
#include "Transaction.h"

class TransactionHistory
{
private:
	LinkedStack<Transaction*> history;
	int nextNumber;
	int createdCount;
	int undoneCount;
	int revenue;

public:
	TransactionHistory();
	~TransactionHistory();

	void commit(Transaction* t, int finishTime);

	Transaction* undoLast();

	Transaction* peekLast() const;

	bool isEmpty() const;

	// getters
	int getSize() const;
	int getCreatedCount() const;
	int getUndoneCount() const;
	int getRevenue() const;
};

#endif