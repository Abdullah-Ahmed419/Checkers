#pragma once
#include "Node.h"

template <class T>
class Stack
{
private:
    Node<T> *topNode;
    int size;

public:
    Stack()
    {
        topNode = nullptr;
        size = 0;
    }

    void push(T value)
    {
        Node<T> *newNode = new Node<T>(value);

        newNode->next = topNode;
        topNode = newNode;

        size++;
    }

    T pop()
    {
        if (isEmpty())
            return T();

        Node<T> *temp = topNode;
        T value = temp->data;

        topNode = topNode->next;

        delete temp;
        size--;

        return value;
    }

    T top()
    {
        if (isEmpty())
            return T();

        return topNode->data;
    }

    bool isEmpty()
    {
        return topNode == nullptr;
    }

    int getSize()
    {
        return size;
    }

    void clear()
    {
        while (topNode != nullptr)
        {
            Node<T> *temp = topNode;
            topNode = topNode->next;

            delete temp;
        }

        size = 0;
    }

    ~Stack()
    {
        clear();
    }
};