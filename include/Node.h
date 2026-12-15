#pragma once

template <class T>
class Node
{
public:
    T data;
    Node<T> *next;
    Node();
    Node(T val);
};

template <class T>
Node<T>::Node()
{
    next = nullptr;
}

template <class T>
Node<T>::Node(T val)
{
    data = val;
    next = nullptr;
}