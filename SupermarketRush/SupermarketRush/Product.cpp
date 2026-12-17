
#include "Product.h"
using namespace std;

Product::Product() {
    id = 0;
    name = "";
    category = "";
    unitPrice = 0;
    stock = 0;
}

Product::Product(int id, const string& name, const string& category, int unitPrice, int stock) {
    this->id = id;
    this->name = name;
    this->category = category;
    this->unitPrice = 0;
    this->stock = 0;
    setUnitPrice(unitPrice);
    setStock(stock);
}
int Product::getId() const {
    return id;
}

string Product::getName() const {
    return name;
}
string Product::getCategory() const {
    return category;
}

int Product::getUnitPrice() const {
    return unitPrice;
}

int Product::getStock() const {
    return stock;
}

void Product::setId(int id) {
    this->id = id;
}

void Product::setName(const string& name) {
    this->name = name;
}

void Product::setCategory(const string& category) {
    this->category = category;
}

void Product::setUnitPrice(int unitPrice) {
    if (unitPrice > 0) {
        this->unitPrice = unitPrice;
    }
}

void Product::setStock(int stock) {
    if (stock >= 0) {
        this->stock = stock;
    }
}