#include "ProductCatalogue.h"
#include "Customer.h"
#include "Transaction.h"
#include <climits>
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
    if (amount > INT_MAX - product->getStock()) {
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
int ProductCatalogue::getProductCount() const {
    return products.getSize();
}

const DoublyLinkedList<Product*>::Node* ProductCatalogue::getHead() const {
    return products.getHead();
}

PurchaseResult* ProductCatalogue::preparePurchase(const Customer& customer) {
    PurchaseResult* result = new PurchaseResult();

    const DoublyLinkedList<CartLine>::Node* cur = customer.getCart().getHead();
    while (cur != nullptr) {
        int id = cur->value.productId;
        int qty = cur->value.quantity;
        cur = cur->next;

        if (qty <= 0) {
            continue;
        }

        Product* p = findById(id);
        if (p == nullptr) {
            if (qty > INT_MAX - result->rejectedUnits) {
                const DoublyLinkedList<SaleLine>::Node* undoCur = result->acceptedLines.getHead();
                while (undoCur != nullptr) {
                    Product* up = findById(undoCur->value.productID);
                    if (up != nullptr) {
                        up->setStock(up->getStock() + undoCur->value.acceptedQuantity);
                    }
                    undoCur = undoCur->next;
                }
                delete result;
                return nullptr;
            }
            result->rejectedUnits += qty;
            continue;
        }

        int stock = p->getStock();
        int accepted = (qty <= stock) ? qty : stock;
        int rejected = qty - accepted;
        int price = p->getUnitPrice();

        bool wouldOverflow =
            (rejected > INT_MAX - result->rejectedUnits) ||
            (accepted > INT_MAX - result->acceptedItems) ||
            (accepted > 0 && price > 0 && accepted > (INT_MAX - result->billTotal) / price);

        if (wouldOverflow) {
          
            const DoublyLinkedList<SaleLine>::Node* undoCur = result->acceptedLines.getHead();
            while (undoCur != nullptr) {
                Product* up = findById(undoCur->value.productID);
                if (up != nullptr) {
                    up->setStock(up->getStock() + undoCur->value.acceptedQuantity);
                }
                undoCur = undoCur->next;
            }
            delete result;
            return nullptr;
        }

        result->rejectedUnits += rejected;

        if (accepted > 0) {
            p->setStock(stock - accepted);
            result->acceptedLines.append(SaleLine(id, accepted, price));
            result->acceptedItems += accepted;
            result->billTotal += accepted * price;
        }
    }

    return result;
}

void ProductCatalogue::restoreStock(const Transaction& tx, UndoRestoreResult& out) {
    out.restoredUnits = 0;
    out.unrestoredUnits = 0;
    out.missingLines.clear();
    out.overflowLines.clear();

    const DoublyLinkedList<SaleLine>::Node* cur = tx.getFirstLine();
    while (cur != nullptr) {
        SaleLine line = cur->value;
        Product* p = findById(line.productID);

        if (p != nullptr && line.acceptedQuantity <= INT_MAX - p->getStock()) {
            p->setStock(p->getStock() + line.acceptedQuantity);
            out.restoredUnits += line.acceptedQuantity;
        }
        else {
            out.unrestoredUnits += line.acceptedQuantity;
            if (p == nullptr)
                out.missingLines.append(line);
            else
                out.overflowLines.append(line);
        }

        cur = cur->next;
    }
}

bool ProductCatalogue::comesBefore(const Product* a, const Product* b, char key, char order) {
    int valA = (key == 'P') ? a->getUnitPrice() : a->getStock();
    int valB = (key == 'P') ? b->getUnitPrice() : b->getStock();

    if (valA != valB) {
        if (order == 'A') {
            return valA < valB;
        }
        return valA > valB;
    }
    return a->getId() < b->getId(); 
}

Product** ProductCatalogue::createSortedView(char key, char order, int& outCount) const {
    outCount = 0;
    if ((key != 'P' && key != 'S') || (order != 'A' && order != 'D')) {
        return nullptr;
    }

    int total = products.getSize();
    if (total == 0) {
        return nullptr;
    }

    Product** view = new Product * [total];
    const DoublyLinkedList<Product*>::Node* cur = products.getHead();
    while (cur != nullptr) {
        if (cur->value != nullptr) {
            view[outCount++] = cur->value;
        }
        cur = cur->next;
    }

    for (int i = 1; i < outCount; i++) {
        Product* picked = view[i];
        int j = i - 1;
        while (j >= 0 && comesBefore(picked, view[j], key, order)) {
            view[j + 1] = view[j];
            j--;
        }
        view[j + 1] = picked;
    }

    return view; 
}

void ProductCatalogue::getLowOrZeroStock(int lowThreshold, DoublyLinkedList<Product*>& outList) const {
    outList.clear();
    const DoublyLinkedList<Product*>::Node* cur = products.getHead();
    while (cur != nullptr) {
        if (cur->value != nullptr && cur->value->getStock() <= lowThreshold) {
            outList.append(cur->value);
        }
        cur = cur->next;
    }
}
