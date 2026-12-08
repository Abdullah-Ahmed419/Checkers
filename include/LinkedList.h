#pragma once
#include "Node.h"
#include <cassert>

template <class T>
class LinkedList
{
private:
    Node<T> *head;
    int size;

public:
    LinkedList();
    LinkedList(const LinkedList<T> &other);
    LinkedList<T> &operator=(const LinkedList<T> &other);

    void addToHead(T value);
    void addToTail(T value);
    void deleteAt(int index);
    Node<T> *getHead();
    bool isEmpty();
    int getSize();
    T getAt(int index);

    void clear();
    void mergeAndClear(LinkedList<T> &other);
    ~LinkedList();
};

template <class T>
LinkedList<T>::LinkedList()
{
    head = nullptr;
    size = 0;
}
template <class T>
Node<T> *LinkedList<T>::getHead()
{
    return head;
}

template <class T>
LinkedList<T>::LinkedList(const LinkedList<T> &other)
{
    head = nullptr;
    size = 0;

    Node<T> *temp = other.head;

    while (temp != nullptr)
    {
        addToTail(temp->data);
        temp = temp->next;
    }
}

template <class T>
LinkedList<T> &LinkedList<T>::operator=(const LinkedList<T> &other)
{
    if (this == &other)
        return *this;

    clear();

    Node<T> *temp = other.head;

    while (temp != nullptr)
    {
        addToTail(temp->data);
        temp = temp->next;
    }

    return *this;
}

template <class T>
void LinkedList<T>::addToHead(T value)
{
    Node<T> *newNode = new Node<T>(value);

    newNode->next = head;
    head = newNode;
    size++;
}

template <class T>
void LinkedList<T>::addToTail(T value)
{
    Node<T> *newNode = new Node<T>(value);
    newNode->next = nullptr;

    if (head == nullptr)
    {
        head = newNode;
    }
    else
    {
        Node<T> *temp = head;

        while (temp->next != nullptr)
            temp = temp->next;

        temp->next = newNode;
    }

    size++;
}

template <class T>
void LinkedList<T>::deleteAt(int index)
{
    if (index < 0 || index >= size)
        return;

    if (index == 0)
    {
        Node<T> *temp = head;
        head = head->next;
        delete temp;
    }
    else
    {
        Node<T> *temp = head;

        for (int i = 0; i < index - 1; i++)
            temp = temp->next;

        Node<T> *nodeToDel = temp->next;
        temp->next = nodeToDel->next;
        delete nodeToDel;
    }

    size--;
}

template <class T>
bool LinkedList<T>::isEmpty()
{
    return size == 0;
}

template <class T>
int LinkedList<T>::getSize()
{
    return size;
}

template <class T>
T LinkedList<T>::getAt(int index)
{
    assert(index >= 0 && index < size);

    Node<T> *temp = head;

    for (int i = 0; i < index; i++)
        temp = temp->next;

    return temp->data;
}

template <class T>
void LinkedList<T>::clear()
{
    while (head != nullptr)
    {
        Node<T> *temp = head;
        head = head->next;
        delete temp;
    }

    size = 0;
}

template <class T>
LinkedList<T>::~LinkedList()
{
    clear();
}

template <class T>
void LinkedList<T>::mergeAndClear(LinkedList<T> &other)
{
    if (this == &other)
        return; // incase someone accidentally does list.merge(list)
    Node<T> *temp = other.head;
    while (temp != NULL)
    {
        addToTail(temp->data);
        temp = temp->next;
    }
    other.clear();
}
