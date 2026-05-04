#ifndef MYLIST_H
#define MYLIST_H

// ---------- Node ----------
template <typename T>
class Node {
public:
    T data;
    Node* next;
    Node(T val);
};

// ---------- List ----------
template <typename T>
class MyList {
    Node<T>* head;
    Node<T>* tail;
public:
    MyList();

    void push_back(T val);
    Node<T>* begin();
    Node<T>* end();
};

#endif
