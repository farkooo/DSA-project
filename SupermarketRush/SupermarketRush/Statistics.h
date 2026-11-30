#pragma once

#ifndef STATISTICS_
#define STATISTICS_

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

public:
	Statistics();

	// adders/setters
	void recordCheckIn(bool isExpress);
	void recordServed(int waitTime, int serviceTime);
	void recordUnserved();
	void recordLeft();
	void recordAutoEscalation();
	void addRejectedUnits(int units);
	void recordCounter(bool isExpress);

	// getters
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
};

#endif
