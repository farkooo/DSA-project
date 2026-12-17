#include "ProductCatalogue.h"
#include "Customer.h"
#include "Transaction.h"
#include <cstdlib>
#include <iostream>

using namespace std;

void require(bool ok, const char* msg) {
    if (!ok) {
        cerr << "FAILED: " << msg << '\n';
        exit(1);
    }
}


void testPartialPurchase() {
    ProductCatalogue cat;
    require(cat.addProduct(101, "Milk", "Dairy", 25, 3), "add Milk");
    require(cat.addProduct(102, "Bread", "Bakery", 10, 0), "add Bread (0 stock)");

    Customer c(1, CustomerType::Regular, 1);
    c.addCartLine(101, 2); 
    c.addCartLine(999, 4); 
    c.addCartLine(102, 2); 
    c.addCartLine(101, 5); 

    PurchaseResult* res = cat.preparePurchase(c);
    require(res->acceptedItems == 3, "3 items accepted");
    require(res->rejectedUnits == 10, "10 units rejected");
    require(res->billTotal == 75, "bill is 75");
    require(res->acceptedLines.getSize() == 2, "2 accepted lines");
    require(cat.findById(101)->getStock() == 0, "Milk stock is now 0");

  
    cat.updatePriceAndStock(101, 99, 0);
    require(res->acceptedLines.getHead()->value.unitPrice == 25, "price stayed 25");

    delete res;
}


void testUndoAfterDelete() {
    ProductCatalogue cat;
    require(cat.addProduct(101, "Milk", "Dairy", 25, 10), "add Milk");
    require(cat.addProduct(102, "Bread", "Bakery", 10, 5), "add Bread");

    Customer c(2, CustomerType::Regular, 1);
    c.addCartLine(101, 3);
    c.addCartLine(102, 2);

    PurchaseResult* res = cat.preparePurchase(c);

    Transaction tx(c.getId(), &c, 1);
    const DoublyLinkedList<SaleLine>::Node* cur = res->acceptedLines.getHead();
    while (cur != nullptr) {
        tx.addLine(cur->value.productID, cur->value.acceptedQuantity, cur->value.unitPrice);
        cur = cur->next;
    }
    delete res;

    require(cat.removeById(102), "delete Bread");

    UndoRestoreResult report;
    cat.restoreStock(tx, report);

    require(cat.findById(101)->getStock() == 10, "Milk restored to 10");
    require(cat.findById(102) == nullptr, "Bread not recreated");
    require(report.restoredUnits == 3, "3 units restored");
    require(report.unrestoredUnits == 2, "2 units could not be restored");
    require(report.missingLines.getSize() == 1, "1 missing line logged");
}

int main() {
    testPartialPurchase();
    testUndoAfterDelete();
    cout << "All ProductCatalogue tests passed.\n";
    return 0;
}