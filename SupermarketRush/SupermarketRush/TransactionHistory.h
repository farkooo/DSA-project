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

	// Omar calls this when a service ends.
	void commit(Transaction* t, int finishTime, Statistics& statistics);

	// Yousef calls this for event Z. It returns nullptr if history is empty.
	// Tarek restores each accepted line and logs any product that is missing.
	// Delete the returned transaction after restoring stock.
	Transaction* undoLast(Statistics& statistics);

	Transaction* peekLast() const;

	bool isEmpty() const;

	int getSize() const;
	int getCreatedCount() const;
	int getUndoneCount() const;
	int getRevenue() const;
};

class ProductCatalogue;
class DoneCustomers;
class Customer;

struct UndoResult
{
	bool success;
	int discardedLines;
	int discardedUnits;
	int executionTime;
};

class TransactionAdapter
{
private:
	TransactionHistory& history;
	Statistics& statistics;
	DoneCustomers& doneCustomers;

public:
	TransactionAdapter(TransactionHistory& history, Statistics& statistics, DoneCustomers& doneCustomers);

	bool recordCompletion(Customer* customer, int counterId, int finishTime, const PurchaseResult& result);

	bool recordUnserved(Customer* customer);

	void recordRejectedUnits(int count);

	UndoResult undoLastTransaction(ProductCatalogue& catalogue, int executionTime);
};

#endif