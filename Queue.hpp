/*
    Author: Aaron Rodriguez
    Date: 2/17/26
    Description: Queue class
*/


//////////////////////////////
//PASTED FROM QUEUE ASSIGNMENT


#pragma once
#ifndef QUEUE_HPP
#define QUEUE_HPP

#include "Node.hpp"     
#include <iostream>
#include <concepts>

template <typename T>
class Queue {
    private:
        Node<T>* frontPtr; //head of Queue
        Node<T>* tailPtr;  //back of Queue
        int size;

    public:
        Queue();
        ~Queue();

        void enqueue(const T& item);
        T dequeue();
        T front() const;
        bool isEmpty() const;
        int getSize() const;
        void empty();
};

//constructor
template <typename T>
Queue<T>::Queue() {
    frontPtr = nullptr;
    tailPtr = nullptr;
    size = 0;
}

//enqueue
template <typename T>
void Queue<T>::enqueue(const T& item) {
    Node<T>* newNode = new Node<T>(item);

    if (isEmpty()) {
        frontPtr = newNode; //if queue is empty add new node
        tailPtr = newNode;
    }
    else {
        tailPtr->setNext(newNode); //else add to back
        tailPtr = newNode;
    }

    size++;
}

//dequeue
template <typename T>
T Queue<T>::dequeue() {
    if (isEmpty())
        throw std::underflow_error("Can't dequeue from an empty Queue");

    Node<T>* temp = frontPtr;
    T value = temp->getData();
    frontPtr = frontPtr->getNext();
    delete temp; //deletes head node

    size--;

    if (size == 0)
        tailPtr = nullptr;

    return value;
}

//front()
template <typename T>
T Queue<T>::front() const {
    if (isEmpty())
        throw std::underflow_error("Nothing on the front of the Queue");
    //return the data stored in the head node
    return frontPtr->getData();
}

//isEmpty
template <typename T>
bool Queue<T>::isEmpty() const {
    return size == 0; //returns false if queue has any data
}

//getSize
template <typename T>
int Queue<T>::getSize() const {
    return size;
}

//empty
template <typename T>
void Queue<T>::empty() {
    while (!isEmpty())
        dequeue();
}

//deconstructor
template <typename T>
Queue<T>::~Queue() {
    empty();
}

#endif

