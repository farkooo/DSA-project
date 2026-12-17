#pragma once

#ifndef SALE_LINE_
#define SALE_LINE_

#include "DoublyLinkedList.h"

class SaleLine
{
public:
	int productID;
	int acceptedQuantity;
	int unitPrice;

	SaleLine()
	{
		productID = 0;
		acceptedQuantity = 0;
		unitPrice = 0;
	}

	SaleLine(int id, int qty, int price)
	{
		productID = id;
		acceptedQuantity = qty;
		unitPrice = price;
	}

	int lineTotal() const
	{
		return acceptedQuantity * unitPrice;
	}
};

struct PurchaseResult
{
	int acceptedItems;
	int rejectedUnits;
	int billTotal;
	DoublyLinkedList<SaleLine> acceptedLines;
};

#endif