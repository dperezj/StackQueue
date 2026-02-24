//
// Created by dayro on 2/18/2026.
//

#ifndef STACKQUEUE_MYSTACK_H
#define STACKQUEUE_MYSTACK_H


template<typename Type>
class MyStack {
public:
    virtual ~MyStack() = default;

    //reverses elements in the stack
    virtual void reverse() = 0;
    // accepts an integer to indicate the number elements from the top are rotated to the bottom
    virtual void rotateRight(int)=0;
    //accepts a value then removes all instances of that value
    virtual void remove(Type&) = 0;
    //checks that the stack contains the element
    virtual int contains(Type&) = 0;
    //checks if stack is sorted (descending)
    virtual bool isSorted() = 0;
    //removes all odd-index elements
    virtual void keepEven() = 0;
    //removes the top half of the stack
    virtual void removeTopHalf() = 0;
    //duplicates every element
    virtual void duplicateAll() = 0;

    //basic stack methods
    virtual void pop() = 0;
    virtual void peek() = 0;
    virtual void push(Type&) = 0;
    virtual bool isEmpty() = 0;
    virtual int size() = 0;
};
#endif