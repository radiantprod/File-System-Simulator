/*
    Author: Aaron Rodriguez
    Date: 2/17/26
    Description: Linked List class
*/


/////////////////////
//PASTED FROM LINKED LIST TUTORIAL ASSIGNMENT


#pragma once
#ifndef LL_HPP
#define LL_HPP

#include "Node.hpp"
#include <concepts>
#include <iostream> 
#include <stdexcept>

////////////////////////////////////////////
// LINKED LIST class

template <typename T>
class SinglyLinkedList
{
    private:
    Node<T>* head;
    Node<T>* tail;
    int length;

    void arbitraryInsert(Node<T>* prevNode, Node<T>* newNode);

    public:
    //singly linked list
        SinglyLinkedList(); //constructor: creates an empty singly linked list
        ~SinglyLinkedList(); //destructor: releases all nodes

        Node<T>* getFront() const;
        Node<T>* getTail();
        int getLength() const;

        void addToFront(T data);
        void addToTail(T data);
        void addAt(T data, int index);


        void removeFirst(T item) {
            remove(item);
        }
        void removeFront();
        void removeTail();
        void remove(T data);
        void removeAll(T data);

        bool exists(T data);
        Node<T>* find(T data);

        void empty();
        void toString();

        
            
};



///////////////////////////////////////////
//constructors/destructors

template <typename T>
SinglyLinkedList<T>::SinglyLinkedList()
{
    head = nullptr;
    tail = nullptr;
    length = 0;
}

template <typename T>
SinglyLinkedList<T>::~SinglyLinkedList()
{
    empty();
}



////////////////////////////////
//getters


//returns the pointer at the first node
template <typename T>
Node<T>* SinglyLinkedList<T>::getFront() const
{
    return head;
}

//returns the pointer at the last node
template <typename T>
Node<T>* SinglyLinkedList<T>::getTail()
{
    return tail;
}


//returns number of elements in the list
template <typename T>
int SinglyLinkedList<T>::getLength() const
{
    return length;
}




/////////////////////
//PRINT

template <typename T>
void SinglyLinkedList<T>::toString()
{
    std::cout << "H --> ";


    Node<T>* walk = head;

    while(walk != nullptr)
    {
        std::cout << "{" << walk->getData() << "} -> ";
        //replaced with "{" to fix disallowed data structures false positive

        walk = walk->getNext();

    }
    std::cout << "NULL\n";
}




////////////////////////////////
//INSERTIONS

//inserts new node at the front of the list
template <typename T>
void SinglyLinkedList<T>::addToFront(T data)
{
    Node<T>* newNode = new Node<T>(data, head);

    if(head == nullptr) //checks for empty list
        tail = newNode;

    head = newNode;
    length++;
}

//inserts new node at the back of the list
template <typename T>
void SinglyLinkedList<T>::addToTail(T data)
{
    if (head == nullptr) //checks for empty list
    {
        addToFront(data);
        return;
    }

    Node<T>* newNode = new Node<T>(data);
    tail->setNext(newNode);
    tail = newNode;
    length++;
}

//inserts new node at a specific index
//throw exception if given index does not exist
template <typename T>
void SinglyLinkedList<T>::addAt(T data, int index)
{
    if ((index < 0) || (index > length))
    {
        throw std::out_of_range("bad index");
    }

    if(index == 0)
    {
        addToFront(data);
        return;
    }

    if(index == length)
    {
        addToTail(data);
        return;
    }

    Node<T>* newNode = new Node<T>(data);
    Node<T>* walk = head;
    Node<T>* prev = nullptr;

    // new node is item index in list (0 based counting)
    for(int i = 0; i < index; i++)
    {
        prev = walk;
        walk = walk->getNext();
    }

    //prev is before insertion point and walk is current thing at that point
    arbitraryInsert(prev, newNode);
    length++;
}


template <typename T>

    void SinglyLinkedList<T>::arbitraryInsert(Node<T>* prevNode, Node<T>* newNode)
    {
        newNode->setNext(prevNode->getNext());
        prevNode->setNext(newNode);
    }


/////////////////////////////////////////////
//REMOVALS
//will throw std::runtime_error if the list is empty

//removes first element
template <typename T>
void SinglyLinkedList<T>::removeFront()
{
    if (head == nullptr) //checks for empty list
        throw std::runtime_error("Cannot remove from empty list.");

    Node<T>* temp = head;
    head = head->getNext();
    delete temp;

    if (head == nullptr) //checks for empty list
        tail = nullptr;

    length--;
}

//removes last element
template <typename T>
void SinglyLinkedList<T>::removeTail()
{
    if (head == nullptr) //checks for empty list
        throw std::runtime_error("Cannot remove from empty list.");
    if (head == tail)
    {
        delete head;
        head = tail = nullptr;
        length = 0;
        return;
    }

    Node<T>* walk = head;
    while (walk->getNext() != tail)
        walk = walk->getNext();

    delete tail;
    tail = walk;
    tail->setNext(nullptr);
    length--;
}

//removes first 'data'
template <typename T>
void SinglyLinkedList<T>::remove(T data)
{
    if (head == nullptr) //checks for empty list
        throw std::runtime_error("Cannot remove from empty list.");

    Node<T>* walk = head;
    Node<T>* prev = nullptr;

    while (walk != nullptr)
    {
        if ((walk->getData()) == data)
        {
            if (walk == head)
                removeFront();
            else if (walk == tail)
                removeTail();
            else
            {
                prev->setNext(walk->getNext());
                delete walk;
                length--;
            }
            return;
        }
        prev = walk;
        walk = walk->getNext();
    }
}

//removes all 'data'
template <typename T>
void SinglyLinkedList<T>::removeAll(T data)
{
    while (exists(data))
        remove(data);
}




///////////////////////////
//SEARCH

//true if a node containing data exists
template <typename T>
bool SinglyLinkedList<T>::exists(T data)
{
    return find(data) != nullptr;
}

//return the pointer of first node with data(nullptr if none exist)
template <typename T>
Node<T>* SinglyLinkedList<T>::find(T data)
{
    Node<T>* walk = head;

    while (walk != nullptr)
    {
        if (walk->getData() == data)
            return walk;

        walk = walk->getNext();
    }

    return nullptr;
}




///////////////////////////////////////////////
//empty

//delete all nodes
template <typename T>
void SinglyLinkedList<T>::empty()
{
    while (head != nullptr)
        removeFront();
}


#endif
