#pragma once
#include "LinkedList.hpp"

template <typename T>
class Stack
{
protected:
    SinglyLinkedList<T> list;

public:
    void push(T value) { list.insertFirst(value); }
    void pop() { list.deleteFirst(); }
    T top() const { return list.getHead(); }
    size_t size() const { return list.getSize(); }
    bool isEmpty() const { return list.isEmpty(); }
    void print() { list.traverse(); }
};

template <typename T>
class Queue
{
private:
    SinglyLinkedList<T> list;

public:
    void enqueue(T value) { list.insertLast(value); }
    void dequeue() { list.deleteFirst(); }
    T front() const { return list.getHead(); }
    T back() const { return list.getTail(); }
    size_t size() const { return list.getSize(); }
    bool isEmpty() const { return list.isEmpty(); }
    void print() { list.traverse(); }
};

template <typename T>
class MultiLinkedList
{
protected:
    DoublyLinkedList<Queue<T>> parents;
    typename DoublyLinkedList<Queue<T>>::NodeType *currentParentNode;

public:
    MultiLinkedList() : parents(), currentParentNode(nullptr) {}

    void addParent()
    {
        Queue<T> newEmptyQueue;
        parents.insertFirst(newEmptyQueue);
    }

    void resetParentCursorToHead()
    {
        currentParentNode = parents.getHeadNode()->next;
        if (currentParentNode == parents.getTailNode())
        {
            currentParentNode = nullptr;
        }
    }

    void moveParentCursorToNext()
    {
        if (currentParentNode != nullptr && currentParentNode->next != parents.getTailNode())
        {
            currentParentNode = currentParentNode->next;
        }
    }

    void moveParentCursorToPrev()
    {
        if (currentParentNode != nullptr && currentParentNode->prev != parents.getHeadNode())
        {
            currentParentNode = currentParentNode->prev;
        }
    }

    bool isParentCursorValid() const
    {
        return currentParentNode != nullptr && currentParentNode != parents.getTailNode();
    }

    Queue<T> &getHeadChild() { return currentParentNode->data; }
    const Queue<T> &getHeadChild() const { return currentParentNode->data; }

    bool isEmpty() const { return parents.isEmpty(); }
    size_t getNumberOfParentLists() const { return parents.getSize(); }
};
