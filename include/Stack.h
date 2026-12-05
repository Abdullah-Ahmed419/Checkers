#pragma once

template <class T>
class Stack
{
private:

    struct Node
    {
        T data;
        Node* next;

        Node(T value)
        {
            data = value;
            next = NULL;
        }
    };

    Node* topNode;
    int size;

public:

    Stack()
    {
        topNode = NULL;
        size = 0;
    }

    void push(T value)
    {
        Node* newNode = new Node(value);

        newNode->next = topNode;
        topNode = newNode;

        size++;
    }

    T pop()
    {
        if (isEmpty())
            return T();

        Node* temp = topNode;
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
        return topNode == NULL;
    }

    void clear()
    {
        while (topNode != NULL)
        {
            Node* temp = topNode;
            topNode = topNode->next;

            delete temp;
        }

        size = 0;
    }

    ~Stack()
    {
        clear();
    }
   
private:

    Stack(const Stack& other);
    Stack& operator=(const Stack& other);
};
