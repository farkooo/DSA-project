#pragma once

#include <string>
#include "Product.h"
#include "DoublyLinkedList.h"

// ProductCatalogue catalogue;                                      // creates an empty product catalogue
// catalogue.addProduct(101, "Milk", "Dairy", 25, 40);              // creates & adds a Product on the heap; returns false if ID exists or price <= 0 / stock < 0
// Product* p = catalogue.findById(101);                            // returns Product* with ID 101, or nullptr if not found (always check != nullptr!)
// Product* p2 = catalogue.findByExactName("Milk");                 // returns Product* named "Milk", or nullptr if not found (always check != nullptr!)
// catalogue.updatePriceAndStock(101, 28, 35);                      // sets new unitPrice and stock for ID 101; returns false if missing or invalid
// catalogue.restock(101, 10);                                      // adds 10 units to ID 101's stock; returns false if missing or amount <= 0
// catalogue.removeById(101);                                       // removes ID 101 from list and deletes its Product object; returns false if missingg

using namespace std;
class ProductCatalogue {
private:
    DoublyLinkedList<Product*> products;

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
};