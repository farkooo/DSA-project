#include "Statistics.h"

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