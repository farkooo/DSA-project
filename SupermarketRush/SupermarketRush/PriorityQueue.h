#pragma once

template <typename T>
class PriorityQueue
{
private:
    T* heap;
    int capacity;
    int size;

    void resize()
    {
        int newCapacity = capacity * 2;
        T* newHeap = new T[newCapacity];
        for (int i = 0; i < size; ++i)
        {
            newHeap[i] = heap[i];
        }
        delete[] heap;
        heap = newHeap;
        capacity = newCapacity;
    }

    void swapElements(int i, int j)
    {
        T temp = heap[i];
        heap[i] = heap[j];
        heap[j] = temp;
    }

    bool hasHigherPriority(T a, T b) const
    {
        if (a->getPriorityScore() != b->getPriorityScore())
            return a->getPriorityScore() < b->getPriorityScore();

        if (a->getCheckInTime() != b->getCheckInTime())
            return a->getCheckInTime() < b->getCheckInTime();

        return a->getId() < b->getId();
    }

    void heapifyUp(int index)
    {
        while (index > 0)
        {
            int parent = (index - 1) / 2;
            if (hasHigherPriority(heap[index], heap[parent]))
            {
                swapElements(index, parent);
                index = parent;
            }
            else
            {
                break;
            }
        }
    }

    void heapifyDown(int index)
    {
        while (true)
        {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int highest = index;

            if (left < size && hasHigherPriority(heap[left], heap[highest]))
                highest = left;

            if (right < size && hasHigherPriority(heap[right], heap[highest]))
                highest = right;

            if (highest != index)
            {
                swapElements(index, highest);
                index = highest;
            }
            else
            {
                break;
            }
        }
    }

public:
    PriorityQueue(int initialCapacity = 32)
        : capacity(initialCapacity > 0 ? initialCapacity : 32), size(0)
    {
        heap = new T[capacity];
    }

    ~PriorityQueue()
    {
        delete[] heap;
    }

    PriorityQueue(const PriorityQueue&) = delete;
    PriorityQueue& operator=(const PriorityQueue&) = delete;

    
    void enqueue(T item)
    {
        if (item == nullptr)
            return;

        if (size == capacity)
            resize();

        heap[size] = item;
        heapifyUp(size);
        size++;
    }

    
    T peek() const
    {
        if (size == 0)
            return nullptr;
        return heap[0];
    }

  
    T dequeue()
    {
        if (size == 0)
            return nullptr;

        T topItem = heap[0];
        heap[0] = heap[size - 1];
        size--;

        if (size > 0)
            heapifyDown(0);

        return topItem;
    }

    bool removeById(int customerId)
    {
        int index = -1;
        for (int i = 0; i < size; ++i)
        {
            if (heap[i] != nullptr && heap[i]->getId() == customerId)
            {
                index = i;
                break;
            }
        }

        if (index == -1)
            return false;

        heap[index] = heap[size - 1];
        size--;

        if (index < size)
        {
            heapifyUp(index);
            heapifyDown(index);
        }
        return true;
    }

    bool isEmpty() const { return size == 0; }
    int getSize() const { return size; }
    void copyPointersTo(PriorityQueue<T>& view) const {
        for (int i = 0; i < size; ++i) view.enqueue(heap[i]);
    }
};