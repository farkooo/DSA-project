#pragma once
#include <string>

// p->getId();                  // returns the product's unique integer ID
// p->getName();                // returns the product's name
// p->getCategory();            // returns the product's category
// p->getPrice();               // returns the current unit price
// p->getStock();               // returns the current available stock
// p->setPrice(30);             // updates the unit price (must be > 0)
// p->setStock(50);             // sets the stock to a new value (must be >= 0)
// p->addStock(10);             // adds quantity to current stock (restock)
// p->deductStock(3);           // subtracts quantity from stock if enough is available


using namespace std;
class Product {
private:
    int id;
    string name;
    string category;
    int unitPrice;
    int stock;

public:
    Product();
    Product(int id, const string& name, const string& category, int unitPrice, int stock);

    int getId() const;
    string getName() const;
    string getCategory() const;
    int getUnitPrice() const;
    int getStock() const;

    void setId(int id);
    void setName(const string& name);
    void setCategory(const string& category);
    void setUnitPrice(int unitPrice);
    void setStock(int stock);
};