#include <iostream>
#include "LinkedList.hpp"

template <typename T>
SinglyLinkedList<T>::~SinglyLinkedList()
{
    Node *current = head;
    while (current)
    {
        Node *temp = current;
        current = current->next;
        delete temp;
    }
    head = tail = nullptr;
    size = 0;
}

template <typename T>
SinglyLinkedList<T>::SinglyLinkedList(const SinglyLinkedList<T> &other) : SinglyLinkedList()
{
    Node *currentOther = other.head->next;
    while (currentOther)
    {
        insertLast(currentOther->data);
        currentOther = currentOther->next;
    }
}

template <typename T>
SinglyLinkedList<T> &SinglyLinkedList<T>::operator=(const SinglyLinkedList<T> &other)
{
    if (this == &other)
    {
        return *this;
    }

    Node *current = head;
    while (current)
    {
        Node *temp = current;
        current = current->next;
        delete temp;
    }

    head = new Node(T{});
    tail = head;
    size = 0;

    Node *currentOther = other.head->next;
    while (currentOther)
    {
        insertLast(currentOther->data);
        currentOther = currentOther->next;
    }
    return *this;
}

template <typename T>
bool SinglyLinkedList<T>::isEmpty() const
{
    return head == tail;
}

template <typename T>
size_t SinglyLinkedList<T>::getSize() const
{
    return size;
}

template <typename T>
T SinglyLinkedList<T>::getHead() const
{
    return head->next->data;
}

template <typename T>
T SinglyLinkedList<T>::getTail() const
{
    return tail->data;
}

template <typename T>
void SinglyLinkedList<T>::insertLast(T value)
{
    Node *newNode = new Node(value);
    tail->next = newNode;
    tail = newNode;
    size++;
}

template <typename T>
void SinglyLinkedList<T>::insertFirst(T value)
{
    Node *newNode = new Node(value);
    if (head == tail)
    {
        head->next = newNode;
        tail = newNode;
    }
    else
    {
        newNode->next = head->next;
        head->next = newNode;
    }
    size++;
}

template <typename T>
void SinglyLinkedList<T>::deleteFirst()
{
    if (isEmpty())
        return;

    Node *del = head->next;
    head->next = del->next;
    delete del;
    size--;

    if (head->next == nullptr)
        tail = head;
}

template <typename T>
void SinglyLinkedList<T>::traverse()
{
    int i = 1;
    Node *current = head->next;
    do{
        std::cout << current->data;
        current = current->next;
    }
    while (current != head->next);
}


// Doubly Linked List

template <typename T>
DoublyLinkedList<T>::~DoublyLinkedList()
{
    Node *current = head;
    while (current)
    {
        Node *temp = current;
        current = current->next;
        delete temp;
    }
}

template <typename T>
bool DoublyLinkedList<T>::isEmpty() const
{
    return head->next == tail;
}

// template <typename T>
// T DoublyLinkedList<T>::getHead() const
// {
//     return head->next->data;
// }

// For modifiable access
template <typename T>
T &DoublyLinkedList<T>::getHead()
{
    return head->next->data;
}

// For read-only (const) access
template <typename T>
const T &DoublyLinkedList<T>::getHead() const
{
    return head->next->data;
}

template <typename T>
T DoublyLinkedList<T>::getTail() const
{
    return tail->prev->data;
}

template <typename T>
typename DoublyLinkedList<T>::NodeType *DoublyLinkedList<T>::getHeadNode() const
{
    return head;
}

template <typename T>
typename DoublyLinkedList<T>::NodeType *DoublyLinkedList<T>::getTailNode() const
{
    return tail;
}

template <typename T>
size_t DoublyLinkedList<T>::getSize() const
{
    return size;
}

template <typename T>
void DoublyLinkedList<T>::insertLast(T value)
{
    Node *newNode = new Node(value);
    newNode->next = tail;
    newNode->prev = tail->prev;
    tail->prev->next = newNode;
    tail->prev = newNode;
    size++;
}

template <typename T>
void DoublyLinkedList<T>::insertFirst(T value)
{
    Node *newNode = new Node(value);
    newNode->next = head->next;
    newNode->prev = head;
    head->next->prev = newNode;
    head->next = newNode;

    size++;
}

template <typename T>
void DoublyLinkedList<T>::traverse()
{
    Node *current = head->next;
    while (current != tail)
    {
        std::cout << current->data;
        current = current->next;
    }
}