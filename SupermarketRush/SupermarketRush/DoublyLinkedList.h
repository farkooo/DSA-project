#pragma once

// DoublyLinkedList<Product*> list;             // creates an empty doubly linked list of T
// list.append(value);                           // creates a new Node at the back and increments size
// headNode = list.getHead();               // returns pointer to first Node (or nullptr if empty); has ->value and ->next
// list.remove(nodePtr);                          // unlinks and deletes that specific Node in O(1); safe if nodePtr is nullptr
// list.clear();                                  // deletes all internal Nodes and resets head/tail/size (delete pointed-to objects first if T is a pointer)
// list.isEmpty();                                // returns true if size == 0
// list.getSize();                                // returns current number of nodes in the list

template <typename T>
class DoublyLinkedList {
public:
    struct Node {
        T value;
        Node* previous;
        Node* next;

        Node(const T& val) {
            value = val;
            previous = nullptr;
            next = nullptr;
        }
    };

private:
    Node* head;
    Node* tail;
    int size;

public:
    DoublyLinkedList() {
        head = nullptr;
        tail = nullptr;
        size = 0;
    }

    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    ~DoublyLinkedList() {
        clear();
    }

    const Node* getHead() const {
        return head;
    }

    Node* getHead() {
        return head;
    }

    const Node* getTail() const {
        return tail;
    }

    Node* getTail() {
        return tail;
    }

    void append(const T& value) {
        Node* node = new Node(value);
        if (size == 0) {
            head = node;
            tail = node;
        }
        else {
            node->previous = tail;
            tail->next = node;
            tail = node;
        }
        size++;
    }

    void remove(Node* node) {
        if (node == nullptr) {
            return;
        }

        if (node->previous != nullptr) {
            node->previous->next = node->next;
        }
        else {
            head = node->next;
        }

        if (node->next != nullptr) {
            node->next->previous = node->previous;
        }
        else {
            tail = node->previous;
        }

        delete node;
        size--;
    }

    void clear() {
        Node* current = head;
        while (current != nullptr) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }
        head = nullptr;
        tail = nullptr;
        size = 0;
    }

    bool isEmpty() const {
        return size == 0;
    }

    int getSize() const {
        return size;
    }
};

