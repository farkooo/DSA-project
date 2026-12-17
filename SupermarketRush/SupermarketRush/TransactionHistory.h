#pragma once

#ifndef TRANSACTION_HISTORY_
#define TRANSACTION_HISTORY_

#include "LinkedStack.h"
#include "Transaction.h"
#include "Statistics.h"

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
	TransactionHistory(const TransactionHistory&) = delete;
	TransactionHistory& operator=(const TransactionHistory&) = delete;

	// Omar: call this when a service finishes.
	void commit(Transaction* t, int finishTime, Statistics& statistics);

	// Yousef: call this for event Z. A nullptr means there is nothing to undo.
	// Tarek: restore the accepted lines. Log and skip products that no longer exist.
	// Delete the returned transaction after restoring stock.
	Transaction* undoLast(Statistics& statistics);

	Transaction* peekLast() const;

	bool isEmpty() const;

	// getters
	int getSize() const;
	int getCreatedCount() const;
	int getUndoneCount() const;
	int getRevenue() const;
    const auto* getTop() const { return history.getTop(); }
};

#endif