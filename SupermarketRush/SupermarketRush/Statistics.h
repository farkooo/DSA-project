#pragma once

#ifndef STATISTICS_
#define STATISTICS_

#include <iostream>
#include "DoublyLinkedList.h"

class Product;

class Statistics
{
private:
	int totalCustomers;
	int expressCustomers;
	int regularCustomers;
	int servedCount;
	int unservedCount;
	int leftCount;
	int autoEscalatedCount;
	int rejectedUnits;
	int totalWaitTime;
	int totalServiceTime;
	int totalCounters;
	int expressCounters;
	int standardCounters;
	int transactionCount;
	int undoneTransactionCount;
	int revenue;

public:
	Statistics();

	void recordCheckIn(bool isExpress);
	void recordServed(int waitTime, int serviceTime);
	void recordUnserved();
	void recordLeft();
	void recordAutoEscalation();
	void addRejectedUnits(int units);
	void recordCounter(bool isExpress);
	void recordTransaction(int billTotal);
	void recordUndoneTransaction(int billTotal);

	int getTotalCustomers() const;
	int getExpressCustomers() const;
	int getRegularCustomers() const;
	int getServedCount() const;
	int getUnservedCount() const;
	int getLeftCount() const;
	int getAutoEscalatedCount() const;
	int getRejectedUnits() const;
	int getTotalCounters() const;
	int getExpressCounters() const;
	int getStandardCounters() const;
	double getAverageWait() const;
	double getAverageService() const;
	double getAutoEscalatedPercent() const;
	int getTransactionCount() const;
	int getUndoneTransactionCount() const;
	int getRevenue() const;

	// Tarek passes products with zero stock. Yousef writes this at the end of the report.
	void writeReport(std::ostream& output, const DoublyLinkedList<Product*>& zeroStockProducts) const;
};

#endif