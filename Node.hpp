/*
    Author: Aaron Rodriguez
    Date: 2/20/26
    Description: Node Class
*/


/////////////////////////////////////
//COPIED FROM STACK & QUEUE ASSIGNMENT


#pragma once
#ifndef NODE_HPP
#define NODE_HPP

#include <concepts>


template <typename T>
class Node {
    private:
        T data;
        Node<T>* next;

    public:
        Node();
        Node(T data);
        Node(T data, Node<T>* next);

        Node<T>* getNext();
        void setNext(Node<T>* next);
        T& getData() { return data; } //const and non const version to fix error in FileSystem
        const T& getData() const { return data; }
        void setData(T data);

};

//constructor
template <typename T>
Node<T>::Node() : data(), next(nullptr) {}

//data only constructor
template <typename T>
Node<T>::Node(T data) : data(data), next(nullptr) {}

//full constructor
template <typename T>
Node<T>::Node(T data, Node<T>* next) : data(data), next(next) {}

//getters and setters
template <typename T>
Node<T>* Node<T>::getNext() {
    return next;
}

template <typename T>
void Node<T>::setNext(Node<T>* next) {
    this->next = next;
}

template <typename T>
void Node<T>::setData(T data) {
    this->data = data;
}

#endif

