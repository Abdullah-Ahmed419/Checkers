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
