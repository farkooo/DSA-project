#pragma once
#include "DoublyLinkedList.h"

// FIFO queue built on the existing list. All operations below are O(1).
// For pointer values, the caller owns the pointed-to objects.
template <typename T>
class Queue {
private:
    DoublyLinkedList<T> items;

public:
    void enqueue(const T& value) {
        items.append(value);
    }

    bool dequeue(T& value) {
        typename DoublyLinkedList<T>::Node* first = items.getHead();
        if (first == nullptr)
            return false;

        value = first->value;
        items.remove(first);
        return true;
    }

    bool peek(T& value) const {
        const typename DoublyLinkedList<T>::Node* first = items.getHead();
        if (first == nullptr)
            return false;

        value = first->value;
        return true;
    }

    bool isEmpty() const { return items.isEmpty(); }
    int getSize() const { return items.getSize(); }
};
