#include "Statistics.h"
#include "Product.h"
#include <iostream>

Statistics::Statistics()
{
	totalCustomers = 0;
	expressCustomers = 0;
	regularCustomers = 0;
	servedCount = 0;
	unservedCount = 0;
	leftCount = 0;
	autoEscalatedCount = 0;
	rejectedUnits = 0;
	totalWaitTime = 0;
	totalServiceTime = 0;
	totalCounters = 0;
	expressCounters = 0;
	standardCounters = 0;
	transactionCount = 0;
	undoneTransactionCount = 0;
	revenue = 0;
}

void Statistics::recordCheckIn(bool isExpress)
{
	totalCustomers++;
	if (isExpress)
		expressCustomers++;
	else
		regularCustomers++;
}

void Statistics::recordServed(int waitTime, int serviceTime)
{
	servedCount++;
	totalWaitTime += waitTime;
	totalServiceTime += serviceTime;
}

void Statistics::recordCounter(bool isExpress)
{
	totalCounters++;
	if (isExpress)
		expressCounters++;
	else
		standardCounters++;
}

void Statistics::recordTransaction(int billTotal)
{
	transactionCount++;
	revenue += billTotal;
}

void Statistics::recordUndoneTransaction(int billTotal)
{
	undoneTransactionCount++;
	revenue -= billTotal;
}

void Statistics::recordUnserved() { unservedCount++; }
void Statistics::recordLeft() { leftCount++; }
void Statistics::recordAutoEscalation() { autoEscalatedCount++; }
void Statistics::addRejectedUnits(int u) { rejectedUnits += u; }

int Statistics::getTotalCustomers() const { return totalCustomers; }
int Statistics::getExpressCustomers() const { return expressCustomers; }
int Statistics::getRegularCustomers() const { return regularCustomers; }
int Statistics::getServedCount() const { return servedCount; }
int Statistics::getUnservedCount() const { return unservedCount; }
int Statistics::getLeftCount() const { return leftCount; }
int Statistics::getAutoEscalatedCount() const { return autoEscalatedCount; }
int Statistics::getRejectedUnits() const { return rejectedUnits; }
int Statistics::getTotalCounters() const { return totalCounters; }
int Statistics::getExpressCounters() const { return expressCounters; }
int Statistics::getStandardCounters() const { return standardCounters; }

double Statistics::getAverageWait() const
{
	if (servedCount == 0)
		return 0;
	return (double)totalWaitTime / servedCount;
}

double Statistics::getAverageService() const
{
	if (servedCount == 0)
		return 0;
	return (double)totalServiceTime / servedCount;
}

double Statistics::getAutoEscalatedPercent() const
{
	if (regularCustomers == 0)
		return 0;
	return 100.0 * autoEscalatedCount / regularCustomers;
}

int Statistics::getTransactionCount() const { return transactionCount; }
int Statistics::getUndoneTransactionCount() const { return undoneTransactionCount; }
int Statistics::getRevenue() const { return revenue; }

void Statistics::writeReport(std::ostream& output,
	const DoublyLinkedList<Product*>& zeroStockProducts) const
{
	output << "--- Statistics ---\n";
	output << "Total customers: " << totalCustomers << "\n";
	output << "Express customers: " << expressCustomers << "\n";
	output << "Regular customers: " << regularCustomers << "\n";
	output << "Served customers: " << servedCount << "\n";
	output << "Unserved customers: " << unservedCount << "\n";
	output << "Left customers: " << leftCount << "\n";
	output << "Total counters: " << totalCounters << "\n";
	output << "Express counters: " << expressCounters << "\n";
	output << "Standard counters: " << standardCounters << "\n";
	output << "Average waiting time: " << getAverageWait() << "\n";
	output << "Average service time: " << getAverageService() << "\n";
	output << "Auto-escalated Regular customers (%): "
		<< getAutoEscalatedPercent() << "\n";
	output << "Transactions created: " << transactionCount << "\n";
	output << "Undone transactions: " << undoneTransactionCount << "\n";
	output << "Total revenue: " << revenue << "\n";
	output << "Total rejected units: " << rejectedUnits << "\n";
	output << "Products ending with zero stock:";

	if (zeroStockProducts.isEmpty())
		output << " none";
	else
	{
		const DoublyLinkedList<Product*>::Node* current = zeroStockProducts.getHead();
		while (current != nullptr)
		{
			if (current->value != nullptr)
				output << " " << current->value->getId();
			current = current->next;
		}
	}
	output << "\n";
}
