//
// Created by dayro on 2/18/2026.
//

#ifndef STACKQUEUE_MYARRAYQUEUE_H
#define STACKQUEUE_MYARRAYQUEUE_H
#include <stdexcept>

#include "MyQueue.h"

template<typename Type>
class MyArrayQueue : public MyQueue<Type> {
    Type* data;
    int length;
    int capacity;
    void extendCapacity() {
        int newCapacity = capacity * 2;
        Type* newData = new Type[newCapacity];
        for (int i = 0; i < length; i++) {
            newData[i] = data[i];
        }
        data = newData;
        capacity = newCapacity;
    }

    void shift() {
        for (int i = 0; i < length-1; i++) {
            data[i] = data[i + 1];
        }
    }

public:


    MyArrayQueue(const int& capacity): data(new Type[capacity]), length(0), capacity(capacity) {}
    MyArrayQueue(): data(new Type[10]), length(0), capacity(10) {}
    ~MyArrayQueue() {
        delete[] data;
    }

    //swaps top two elements
    void swapTopTwo() override {
        if (length < 2)
            throw std::out_of_range("Not enough elements to swap");
        Type temp = data[0];
        data[0] = data[1];
        data[1] = temp;
    }
    //accepts a value then removes all instances of that value
    void remove(const Type& entry) override {
        int newIndex = 0;
        for (int i = 0; i < length; i++) {
            if (data[i] != entry) {
                data[newIndex] = data[i];
                newIndex++;
            }
        }
        length = newIndex;
    }
    //checks that the stack contains the element
    int contains(const Type& candidate) override {
        for (int i = 0; i < length; i++) {
            if (data[i] == candidate) return i;
        }
        return -1;
    }
    //pushes all elements of entered queue
    void pushAll(const MyQueue<Type> & newQ)override{
        if (newQ.size() ==0 ) {
            return;
        }
        for (int i = 0; i < newQ.size(); i++) {
            enqueue(newQ[i]);
        }
    }
    //checks if queue is sorted (descending)
    bool isSorted() override {
        if (length < 2) return true;
        for (int i = 1; i < length; i++) {
            if (data[i] > data[i-1]) return false;
        }
        return true;
    }
    //removes bottom half of the queue
    void removeBottomHalf() override {
        length/=2; //because is a shift based queue
    }
    //reverses the top k elements
    void reverseTopK(int& k)override{
        if (k < 0 || k > length)
            throw std::out_of_range("Invalid k");
        for (int i = 0; i < k/2; i++) {
            Type temp = data[i];
            data[i] = data[k-1-i];
            data[k-1-i] = temp;
        }
    }
    //duplicates every element
    void duplicateAll() override {
        if (length == 0) return;
        if (length*2 > capacity) {
            extendCapacity();
        }
        Type* temp = new Type[capacity];
        int newIndex = 0;
        for (int i = 0; i < length; i++) {
            temp[newIndex] = data[i];
            newIndex++;
            temp[newIndex] = data[i];
            newIndex++;
        }
        delete[] data;
        data = temp;
        length*=2;
    }


    //basic queue methods
    virtual Type dequeue() {
        if (isEmpty()) throw std::out_of_range("Cannot peek from empty queue");
        Type toReturn = data[0];
        shift();
        length--;
        return toReturn;
    }
    Type peek() override {
        if (isEmpty()) throw std::out_of_range("Cannot peek from empty queue");
        return data[0];
    }
    void enqueue(Type& entry) override {
        if (length==capacity) {
            extendCapacity();
        }
        data[length] = entry;
        length++;
    }
    bool isEmpty() override {
        return length == 0;
    }
    int size() override {
        return length;
    }
    void clear(){
        length = 0;
    }

};
#endif