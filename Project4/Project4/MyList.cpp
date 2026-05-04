#include "MyList.h"

// ---------- Node Implementation ----------
template <typename T>
Node<T>::Node(T val) 
    : data(val), next(nullptr) 
{}

// ---------- List Implementation ----------
template <typename T>
MyList<T>::MyList()
    : head(nullptr), tail(nullptr) 
{}

template <typename T>
void MyList<T>::push_back(T val) {
    Node<T>* newNode = new Node<T>(val);
    if (!head) {
        head = tail = newNode;
    }
    else {
        tail->next = newNode;
        tail = newNode;
    }
}

template <typename T>
Node<T>* MyList<T>::begin()
{ 
    return head;
}

template <typename T>
Node<T>* MyList<T>::end() 
{ 
    return nullptr; 
}

 //Explicit instantiations for char and MyList<char>
template class MyList<char>;
template class MyList<MyList<char>>;
template class Node<char>;
template class Node<MyList<char>>;
