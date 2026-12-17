#include "TransactionHistory.h"
#include "Customer.h"
#include "DoneCustomers.h"
#include "ProductCatalogue.h"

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

void TransactionHistory::commit(Transaction* t, int finishTime, Statistics& statistics)
{
	if (t == nullptr)
		return;

	t->setNumber(nextNumber);
	nextNumber++;
	t->setFinishTime(finishTime);

	revenue += t->getBillTotal();
	createdCount++;
	statistics.recordTransaction(t->getBillTotal());
	history.push(t);
}

Transaction* TransactionHistory::undoLast(Statistics& statistics)
{
	Transaction* t;
	if (!history.pop(t))
		return nullptr;

	revenue -= t->getBillTotal();
	undoneCount++;
	statistics.recordUndoneTransaction(t->getBillTotal());

	if (t->getCustomer() != nullptr)
		t->getCustomer()->setIsUndone(true);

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

TransactionAdapter::TransactionAdapter(TransactionHistory& transactionHistory,Statistics& statisticsRef, DoneCustomers& doneCustomersRef) : history(transactionHistory), statistics(statisticsRef), doneCustomers(doneCustomersRef)
{
}

bool TransactionAdapter::recordCompletion(Customer* customer, int counterId, int finishTime, const PurchaseResult& result)
{
	if (customer == nullptr || counterId < 1 || result.acceptedItems <= 0)
		return false;

	Transaction* transaction = new Transaction(customer->getId(), customer, counterId);
	const DoublyLinkedList<SaleLine>::Node* current = result.acceptedLines.getHead();
	int acceptedItems = 0;
	while (current != nullptr)
	{
		if (current->value.acceptedQuantity <= 0 || current->value.unitPrice < 0)
		{
			delete transaction;
			return false;
		}

		transaction->addLine(current->value.productID,
			current->value.acceptedQuantity, current->value.unitPrice);
		acceptedItems += current->value.acceptedQuantity;
		current = current->next;
	}

	if (transaction->getLineCount() == 0 || acceptedItems != result.acceptedItems || transaction->getBillTotal() != result.billTotal)
	{
		delete transaction;
		return false;
	}

	customer->setFinishTime(finishTime);
	customer->setAcceptedItems(result.acceptedItems);
	customer->setBillTotal(transaction->getBillTotal());
	customer->setStatus(CustomerStatus::Done);

	history.commit(transaction, finishTime, statistics);
	doneCustomers.add(customer);
	statistics.recordServed(customer->getWaitTime(), customer->getServiceTime());
	return true;
}

bool TransactionAdapter::recordUnserved(Customer* customer)
{
	if (customer == nullptr || customer->getAcceptedItems() != 0)
		return false;

	customer->setStatus(CustomerStatus::Unserved);
	statistics.recordUnserved();
	return true;
}

void TransactionAdapter::recordRejectedUnits(int count)
{
	if (count > 0)
		statistics.addRejectedUnits(count);
}

UndoResult TransactionAdapter::undoLastTransaction(ProductCatalogue& catalogue, int executionTime)
{
	UndoResult result = { false, 0, 0, executionTime };
	Transaction* transaction = history.undoLast(statistics);
	if (transaction == nullptr)
		return result;

	result.success = true;
	const DoublyLinkedList<SaleLine>::Node* current = transaction->getFirstLine();
	while (current != nullptr)
	{
		if (!catalogue.restock(current->value.productID,
			current->value.acceptedQuantity))
		{
			result.discardedLines++;
			result.discardedUnits += current->value.acceptedQuantity;
		}
		current = current->next;
	}

	delete transaction;
	return result;
}