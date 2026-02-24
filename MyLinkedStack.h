//
// Created by dayro on 2/18/2026.
//

#ifndef STACKQUEUE_MYLINKEDSTACK_H
#define STACKQUEUE_MYLINKEDSTACK_H
#include <stdexcept>

#include "MyStack.h"


template<typename Type>
class MyLinkedStack : public MyStack<Type> {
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
    Node* top;

    MyLinkedStack() : length(0), top(nullptr) {}
    ~MyLinkedStack(){
        clear();
    }

    //reverses elements in the stack
    void reverse() override {
        if (isEmpty() || top->next == nullptr) return;
        Node* prev = nullptr;
        Node* current = top;
        Node* next = nullptr;
        while (current != nullptr) {
            next = current->next;
            current->next = prev;
            prev = current;
            current = next;
        }
        top = prev;
    }
    // accepts an integer to indicate the number elements from the top are rotated to the bottom
    void rotateRight(int elements) override {
        if (isEmpty() || elements <= 0) return;
        elements = elements % length;
        if (elements == 0) return;
        Node* current = top;
        for (int i = 1; i < elements; i++) {
            current = current->next;
        }
        Node* newTop = current->next;
        if (newTop == nullptr) return; // nothing to rotate
        current->next = nullptr;
        Node* tail = newTop;
        while (tail->next != nullptr) {
            tail = tail->next;
        }
        tail->next = top;
        top = newTop;
    }
    //accepts a value then removes all instances of that value
    void remove(Type& entry) override {
        if (isEmpty()) {return;}
        if (top == nullptr)
            return;

        // remove first matching nodes if it happens
        while (top != nullptr && top->data == entry)
        {
            Node* temp = top;
            top = top->next;
            delete temp;
            length--;
        }

        Node* current = top;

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
    //checks that the stack contains the element
    int contains(Type& entry) override {
        Node* current = top;
        int index = 0;
        while (current != nullptr) {

            if (current->data == entry) return index;
            current = current->next;
            index++;
        }
        return -1;
    }
    //checks if stack is sorted (descending)
     bool isSorted() override {
        if (top == nullptr || top->next == nullptr)
            return true;
        Node* current = top;
        while (current->next != nullptr) {
            if (current->data < current->next->data) return false;
            current = current->next;
        }
        return true;
    }
    //removes all odd-index elements
    void keepEven() override {
        if (isEmpty()) {return;}
        Node* current = top;
        length=1;
        while (current->next != nullptr) {
            Node* odd = current->next;
            current->next = odd->next;
            delete odd;
            length++;

            if (current->next == nullptr) {
                break;
            }

            current = current->next;

        }
    }
    //removes the top half of the stack
    void removeTopHalf() override {

        int toRemove = length/2;
        for (int i = 0; i < toRemove; i++) {
            Node* temp = top;
            top = temp->next;
            delete temp;
            length--;
        }

    }
    //duplicates every element
    void duplicateAll()override {
        Node* current = top;
        while (current != nullptr) {
            Node* newNode = new Node(current->data);
            newNode->next = current->next;
            current->next = newNode;
            length++;
            current = newNode-> next;
        }
    }

    //basic stack methods
    Type pop() override{
         if (!isEmpty()) {
             throw std::out_of_range("Stack is empty");

         }
         Type ret = top->data;
         Node*temp = top;
         top = top->next;
         length--;
         delete temp;
         return ret;
    }
    Type peek() override{
         if (!isEmpty()) {
             throw std::out_of_range("Stack is empty");
         }
         return top->data;
     }

    void push(const Type& entry)override{
        Node* temp = new Node(entry);
        temp->next = top;
        top = temp;
         length++;
    }
    bool isEmpty()override {
        return length==0;
    }
    int size()override{
        return length;
    }

    void clear() {
        while (!isEmpty()) {
            Node* temp = top;
            top = top->next;
            delete temp;
            length--;
        }
    }
};


#endif