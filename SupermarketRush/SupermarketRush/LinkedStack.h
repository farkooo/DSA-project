#pragma once

#ifndef LINKED_STACK_
#define LINKED_STACK_

#include "Node.h"
#include "StackADT.h"

template <typename T>
class LinkedStack : public StackADT<T>
{
private:
	Node<T>* top;
	int count;

public:
	LinkedStack()
	{
		top = nullptr;
		count = 0;
	}

	LinkedStack(const LinkedStack&) = delete;
	LinkedStack& operator=(const LinkedStack&) = delete;

	bool isEmpty() const
	{
		return top == nullptr;
	}

	bool push(const T& newEntry)
	{
		Node<T>* newNode = new Node<T>(newEntry, top);
		top = newNode;
		count++;
		return true;
	}

	bool pop(T& topEntry)
	{
		if (isEmpty())
			return false;

		Node<T>* temp = top;
		topEntry = top->getItem();
		top = top->getNext();
		delete temp;
		count--;
		return true;
	}

	bool peek(T& topEntry) const
	{
		if (isEmpty())
			return false;

		topEntry = top->getItem();
		return true;
	}

	int getSize() const
	{
		return count;
	}

	~LinkedStack()
	{
		T temp;
		while (pop(temp))
			continue;
	}
    const Node<T>* getTop() const { return top; }
};

#endif