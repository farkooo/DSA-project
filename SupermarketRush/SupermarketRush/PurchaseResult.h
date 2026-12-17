#pragma once
#include "DoublyLinkedList.h"
#include "SaleLine.h"

struct PurchaseResult {
    int acceptedItems = 0;
    int rejectedUnits = 0;
    int billTotal = 0;
    DoublyLinkedList<SaleLine> acceptedLines;

    PurchaseResult() = default;
    PurchaseResult(const PurchaseResult&) = delete;
    PurchaseResult& operator=(const PurchaseResult&) = delete;
};