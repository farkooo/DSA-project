#include "ProductCatalogue.h"
using namespace std;
ProductCatalogue::ProductCatalogue() {}

ProductCatalogue::~ProductCatalogue() {
    DoublyLinkedList<Product*>::Node* current = products.getHead();
    while (current != nullptr) {
        delete current->value;
        current = current->next;
    }
    products.clear();
}

bool ProductCatalogue::addProduct(int id, const string& name, const string& category, int unitPrice, int stock) {
    if (findById(id) != nullptr) {
        return false;
    }
    if (unitPrice <= 0 || stock < 0) {
        return false;
    }

    Product* newProduct = new Product(id, name, category, unitPrice, stock);
    products.append(newProduct);
    return true;
}

Product* ProductCatalogue::findById(int id) const {
    const DoublyLinkedList<Product*>::Node* current = products.getHead();
    while (current != nullptr) {
        if (current->value != nullptr && current->value->getId() == id) {
            return current->value;
        }
        current = current->next;
    }
    return nullptr;
}

Product* ProductCatalogue::findByExactName(const string& name) const {
    const DoublyLinkedList<Product*>::Node* current = products.getHead();
    while (current != nullptr) {
        if (current->value != nullptr && current->value->getName() == name) {
            return current->value;
        }
        current = current->next;
    }
    return nullptr;
}

bool ProductCatalogue::updatePriceAndStock(int id, int unitPrice, int stock) {
    if (unitPrice <= 0 || stock < 0) {
        return false;
    }

    Product* product = findById(id);
    if (product == nullptr) {
        return false;
    }

    product->setUnitPrice(unitPrice);
    product->setStock(stock);
    return true;
}

bool ProductCatalogue::restock(int id, int amount) {
    if (amount <= 0) {
        return false;
    }

    Product* product = findById(id);
    if (product == nullptr) {
        return false;
    }

    product->setStock(product->getStock() + amount);
    return true;
}

bool ProductCatalogue::removeById(int id) {
    DoublyLinkedList<Product*>::Node* current = products.getHead();
    while (current != nullptr) {
        if (current->value != nullptr && current->value->getId() == id) {
            Product* productToDelete = current->value;
            products.remove(current);
            delete productToDelete;
            return true;
        }
        current = current->next;
    }
    return false;
}