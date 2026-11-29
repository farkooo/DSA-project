#pragma once
#include <limits>
#include <string>
#include "Event.h"
#include "DoublyLinkedList.h"

// Requested cart contents from the input file, not accepted sale lines.
struct CartLine {
    int productId;
    int quantity;
};

class CheckInEvent : public Event {
private:
    char customerType;
    int customerId;
    int itemCount;
    DoublyLinkedList<CartLine> cart;

public:
    CheckInEvent(int time, char type, int id)
        : Event(EventType::CheckIn, time), customerType(type),
          customerId(id), itemCount(0) {}

    bool addCartLine(int productId, int quantity) {
        if (quantity <= 0 || itemCount > (std::numeric_limits<int>::max)() - quantity)
            return false;

        cart.append(CartLine{ productId, quantity });
        itemCount += quantity;
        return true;
    }

    char getCustomerType() const { return customerType; }
    int getCustomerId() const { return customerId; }
    int getItemCount() const { return itemCount; }
    const DoublyLinkedList<CartLine>& getCart() const { return cart; }
};

class LeaveEvent : public Event {
private:
    int customerId;

public:
    LeaveEvent(int time, int id) : Event(EventType::Leave, time), customerId(id) {}
    int getCustomerId() const { return customerId; }
};

class UrgentEvent : public Event {
private:
    int customerId;

public:
    UrgentEvent(int time, int id) : Event(EventType::Urgent, time), customerId(id) {}
    int getCustomerId() const { return customerId; }
};

class AddProductEvent : public Event {
private:
    int productId;
    std::string name;
    std::string category;
    int unitPrice;
    int stock;

public:
    AddProductEvent(int time, int id, const std::string& productName,
        const std::string& productCategory, int price, int initialStock)
        : Event(EventType::AddProduct, time), productId(id), name(productName),
          category(productCategory), unitPrice(price), stock(initialStock) {}

    int getProductId() const { return productId; }
    const std::string& getName() const { return name; }
    const std::string& getCategory() const { return category; }
    int getUnitPrice() const { return unitPrice; }
    int getStock() const { return stock; }
};

class DeleteProductEvent : public Event {
private:
    int productId;

public:
    DeleteProductEvent(int time, int id)
        : Event(EventType::DeleteProduct, time), productId(id) {}
    int getProductId() const { return productId; }
};

class UpdateProductEvent : public Event {
private:
    int productId;
    int unitPrice;
    int stock;

public:
    UpdateProductEvent(int time, int id, int price, int newStock)
        : Event(EventType::UpdateProduct, time), productId(id),
          unitPrice(price), stock(newStock) {}
    int getProductId() const { return productId; }
    int getUnitPrice() const { return unitPrice; }
    int getStock() const { return stock; }
};

class RestockEvent : public Event {
private:
    int productId;
    int quantity;

public:
    RestockEvent(int time, int id, int amount)
        : Event(EventType::Restock, time), productId(id), quantity(amount) {}
    int getProductId() const { return productId; }
    int getQuantity() const { return quantity; }
};

class FindByIdEvent : public Event {
private:
    int productId;

public:
    FindByIdEvent(int time, int id) : Event(EventType::FindById, time), productId(id) {}
    int getProductId() const { return productId; }
};

class FindByNameEvent : public Event {
private:
    std::string name;

public:
    FindByNameEvent(int time, const std::string& productName)
        : Event(EventType::FindByName, time), name(productName) {}
    const std::string& getName() const { return name; }
};

class SortEvent : public Event {
private:
    char key;
    char order;

public:
    SortEvent(int time, char sortKey, char sortOrder)
        : Event(EventType::Sort, time), key(sortKey), order(sortOrder) {}
    char getKey() const { return key; }     // P: price, S: stock
    char getOrder() const { return order; } // A: ascending, D: descending
};

class UndoEvent : public Event {
public:
    explicit UndoEvent(int time) : Event(EventType::Undo, time) {}
};
