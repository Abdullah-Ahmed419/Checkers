#include "../include/Node.h"

template <class T>
Node<T>::Node()
{
    data = 0;
    next = NULL;
}

template <class T>
Node<T>::Node(T v)
{
    val = v;
    next = NULL;
}

