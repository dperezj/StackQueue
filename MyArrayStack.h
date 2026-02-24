//
// Created by dayro on 2/18/2026.
//

#ifndef STACKQUEUE_MYARRAYSTACK_H
#define STACKQUEUE_MYARRAYSTACK_H
#include <stdexcept>

#include "MyStack.h"
template<typename Type>
class MyArrayStack : public MyStack<Type>{
    Type* data;
    int capacity;
    int used;

    void extendCapacity() {
        int newCapacity = capacity * 2;
        Type* newData = new Type[newCapacity];
        for (int i = 0; i < used; i++) {
            newData[i] = data[i];
        }
        data = newData;
        capacity = newCapacity;
    }

public:

    MyArrayStack(Type* data) :data(data), capacity(data->capacity), used(data->used){}
    MyArrayStack(const int& capacity) : data(new Type[capacity]), capacity(capacity), used(0) {}
    MyArrayStack() : data(new Type[10]), capacity(10), used(0) {}
    ~MyArrayStack() override {
        delete[] data;
    }
    //reverses elements in the stack
    void reverse() override{
        Type* temp = data;
        data = new Type[capacity];
        for (int i = used-1; i >= 0; i--) {
            data[i] = temp[used-1-i];
        }
    }
    //accepts an integer to indicate the number elements from the top are rotated to the bottom
    void rotateRight(int elements) override {
        if (used == 0) return;
        elements = elements % used;
        if (elements == 0) return;
        Type* temp = new Type[capacity];

        for (int i = 0; i < elements; i++) {
            temp[i] = data[used - elements + i];
        }
        for (int i = 0; i < used - elements; i++) {
            temp[elements + i] = data[i];
        }
        delete[] data;
        data = temp;
    }
    //accepts a value then removes all instances of that value
    void remove(const Type& entry) override {
        int newIndex = 0;

        for (int i = 0; i < used; i++) {
            if (data[i] != entry) {
                data[newIndex] = data[i];
                newIndex++;
            }
        }

        used = newIndex;
    }
    //checks that the stack contains the element
    int contains(Type& candidate) override {
        for (int i = 0; i < used; i++) {
            if (data[i] == candidate) return i;
        }
        return -1;
    }
    //checks if stack is sorted (descending)
    bool isSorted() override {
        if (used < 2) return true;
        for (int i = 1; i < used; i++) {
            if (data[i] > data[i-1]) return false;
        }
        return true;
    }
    //removes all odd-index elements
    void keepEven() override {
        int newIndex = 0;

        for (int i = 0; i < used; i++) {
            if (i%2 == 0) {
                data[newIndex] = data[i];
                newIndex++;
            }
        }

        used = newIndex;
    }
    //removes the top half of the stack
    void removeTopHalf() override  {
        used/=2;
    }
    //duplicates every element
    void duplicateAll() override {
        if (used == 0) return;
        if (used*2 > capacity) {
            extendCapacity();
        }
        Type* temp = new Type[capacity];
        int newIndex = 0;
        for (int i = 0; i < used; i++) {
            temp[newIndex] = data[i];
            newIndex++;
            temp[newIndex] = data[i];
            newIndex++;
        }
        delete[] data;
        data = temp;
        used*=2;
    }

    //basic stack methods
    Type pop() override {
        if (used == 0)
            throw std::out_of_range("Stack is empty");
        used--;
        return data[used];
    }
    Type peek() override {
        if (used == 0)
            throw std::out_of_range("Stack is empty");
        return data[used-1];
    }

    void push(const Type& entry) override {
        if (used == capacity) {
            extendCapacity();
        }
        data[used] = entry;
        used++;
    }
    bool isEmpty() override {
        return used == 0;
    }
    int size() override {
        return used;
    }

};
#endif