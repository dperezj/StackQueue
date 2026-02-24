//
// Created by dayro on 2/18/2026.
//

#ifndef STACKQUEUE_MYLINKEDQUEUE_H
#define STACKQUEUE_MYLINKEDQUEUE_H
#include "MyQueue.h"
#include <iostream>
using namespace std;


template<typename Type>
class MyLinkedQueue : public MyQueue<Type> {
public:
    class Node
    {
    public:
        Type data;
        Node* next;

        Node()                      : next(nullptr) {}
        Node(Type data)             : data(data), next(nullptr) {}
        Node(Type data, Node* next) : data(data), next(next)    {}
    };
    int length;
    Node* front;
    Node* rear;
    //swaps top two elements

    MyLinkedQueue() {
        front = nullptr;
        rear = nullptr;
        length = 0;
    }

    ~MyLinkedQueue() {
        MyLinkedQueue<Type>::clear();
    }
    void swapTopTwo() override {
        if (front == nullptr || front->next == nullptr)
            throw std::out_of_range("Not enough elements to swap");
        Node* temp = front->next;
        front->next = temp->next;
        temp->next = front;
        front = temp;
    }
    //removes all instances of the specified entry
    void remove(Type& entry) override {
        if (isEmpty()) {return;}
        if (front == nullptr)
            return;

        // remove first matching nodes if it happens
        while (front != nullptr && front->data == entry)
        {
            Node* temp = front;
            front = front->next;
            delete temp;
            length--;
        }

        Node* current = front;

        // Remove after first
        while (current != nullptr && current->next != nullptr)
        {
            if (current->next->data == entry)
            {
                Node* temp = current->next;
                current->next = temp->next;
                delete temp;
                length--;
            }
            else
            {
                current = current->next;
            }
        }

    }
    //checks value exist in the queue
     int contains(Type& entry) override {
        Node* current = front;
        int index = 0;
        while (current != nullptr) {
            if (current->data == entry) return index;
            current = current->next;
            index++;
        }
        return -1;
    }
    //pushes all elements of entered queue
    void pushAll(const MyQueue<Type>& nextQ) override {
        if (this == &nextQ)
            throw std::invalid_argument("Cannot push queue into itself");

        Node* current = nextQ->front;
        while (current != nullptr) {
            enqueue(current->data);
            current = current->next;
        }
    }
    //checks if queue is sorted (descending)
     bool isSorted() override{
        if (front == nullptr || front->next == nullptr)
            return true;
        Node* current = front;
        while (current->next != nullptr) {
            if ((current->data) < (current->next->data)) return false;
            current = current->next;
        }
        return true;
    }
    //removes bottom half of the queue
    void removeBottomHalf() override {
        if (isEmpty()) return;
        int keep = (length + 1)/2;
        Node* temp = front;

        for (int i = 0; i < keep; i++) {
            temp = temp->next;
        }

        Node* toDelete = temp->next;
        while (toDelete != nullptr) {
            Node* temp2 = toDelete->next;
            delete toDelete;
            toDelete = temp2;
        }
        temp->next = nullptr;
        rear = temp;
        length=keep;
    }

    //reverses the top k elements
    void reverseTopK(int k) override {
        if (k <= 0 || front == nullptr) return;
        int n = length;
        if (k > n) k = n;

        Node* prev = nullptr;
        Node* current = front;
        Node* next = nullptr;


        Node* kthNode = front;
        for (int i = 0; i < k; i++) {
            next = current->next;
            current->next = prev;
            prev = current;
            current = next;
        }
        kthNode->next = current;
        front = prev;
        if (k == n) {
            rear = kthNode;
        }
    }
    //duplicates every element
    void duplicateAll() override {
        Node* current = front;
        while (current != nullptr) {
            Node* newNode = new Node(current->data);
            newNode->next = current->next;
            current->next = newNode;
            length++;
            if (newNode->next == nullptr)
                rear = newNode;
            current = newNode-> next;
        }
    }

    //basic queue methods
    Type dequeue() override {
        if (isEmpty())
            throw std::out_of_range("Queue is empty");
        Type data = front->data;
        Node* temp = front;
        front = front->next;
        delete temp;
        length--;
        return data;
    }
    Type peek() override {
        if (isEmpty())
            throw std::out_of_range("Queue is empty");
        return front->data;
    }

    void enqueue(const Type& element) override {
        Node* newNode = new Node(element);
        newNode->next = nullptr;
        if (rear == nullptr) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
        length++;
    }

    bool isEmpty() override {
        return length == 0;
    }

    int size() override {
        return length;
    }

    void clear() override {
        while (front != nullptr) {
            Node* temp = front;
            front = front->next;
            delete temp;
        }
        rear = nullptr;
        length = 0;
    }
};
#endif