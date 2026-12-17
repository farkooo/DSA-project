#pragma once

#include <string>
#include "Product.h"
#include "DoublyLinkedList.h"
#include "PurchaseResult.h"

class Customer;
class Transaction;

struct UndoRestoreResult {
    long long restoredUnits = 0;
    long long unrestoredUnits = 0;
    DoublyLinkedList<SaleLine> missingLines;

    UndoRestoreResult() = default;
    UndoRestoreResult(const UndoRestoreResult&) = delete;
    UndoRestoreResult& operator=(const UndoRestoreResult&) = delete;
};

using namespace std;
class ProductCatalogue {
private:
    DoublyLinkedList<Product*> products;

    static bool comesBefore(const Product* a, const Product* b, char key, char order);

public:
    const auto* getHead() const { return products.getHead(); }
    ProductCatalogue();
    ProductCatalogue(const ProductCatalogue&) = delete;
    ProductCatalogue& operator=(const ProductCatalogue&) = delete;
    ~ProductCatalogue();

    bool addProduct(int id, const string& name, const string& category, int unitPrice, int stock);
    Product* findById(int id) const;
    Product* findByExactName(const string& name) const;
    bool updatePriceAndStock(int id, int unitPrice, int stock);
    bool restock(int id, int amount);
    bool removeById(int id);

    
    int getProductCount() const;
    const DoublyLinkedList<Product*>::Node* getHead() const;

    PurchaseResult* preparePurchase(const Customer& customer);
    void restoreStock(const Transaction& tx, UndoRestoreResult& out);
    Product** createSortedView(char key, char order, int& outCount) const;
    void getLowOrZeroStock(int lowThreshold, DoublyLinkedList<Product*>& outList) const;
};