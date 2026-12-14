#pragma once

template <class T>
class Node
{
public:
    T data;
    Node<T> *next;
    Node();
    Node(T v);
};

template <class T>
Node<T>::Node()
{
    data = 0;
    next = NULL;
}

template <class T>
Node<T>::Node(T v)
{
    data = v;
    next = NULL;
}