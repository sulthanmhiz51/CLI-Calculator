#pragma once
#include <cstddef>

template <typename T>
class MultiLinkedList;
template <typename T>
class SinglyLinkedList
{
private:
    struct Node
    {
        T data;
        Node *next;
        Node(const T &value) : data(value), next(nullptr) {}
    };
    Node *head;
    Node *tail;
    size_t size;

public:
    SinglyLinkedList()
    {
        head = new Node(T{});
        tail = head;
        size = 0;
    }
    virtual ~SinglyLinkedList();

    SinglyLinkedList(const SinglyLinkedList<T> &other);

    SinglyLinkedList<T> &operator=(const SinglyLinkedList<T> &other);

    bool isEmpty() const;
    size_t getSize() const;
    T getHead() const;
    T getTail() const;
    void insertLast(T value);
    void insertFirst(T value);
    void deleteFirst();
    void traverse();
    T getFront() const;
};

template <typename T>
class DoublyLinkedList
{
protected:
    struct Node
    {
        T data;
        Node *next, *prev;
        Node(const T &value) : data(value), next(nullptr), prev(nullptr) {}
    };
    Node *head;
    Node *tail;
    size_t size;

public:
    DoublyLinkedList()
    {
        head = new Node(T{});
        tail = new Node(T{});
        head->next = tail;
        tail->prev = head;
        size = 0;
    }

    virtual ~DoublyLinkedList();

    using NodeType = Node;

    bool isEmpty() const;
    size_t getSize() const;
    // T getHead() const;
    T &getHead();
    const T &getHead() const;
    T getTail() const;
    NodeType *getHeadNode() const;
    NodeType *getTailNode() const;
    void insertLast(T value);
    void insertFirst(T value);
    void traverse();

    friend class MultiLinkedList<T>;
};

#include "LinkedList.tpp"