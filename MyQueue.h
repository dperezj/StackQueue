//
// Created by dayro on 2/18/2026.
//

#ifndef STACKQUEUE_MYQUEUE_H
#define STACKQUEUE_MYQUEUE_H

template<typename Type>
class MyQueue {
public:
    virtual ~MyQueue() = default;

    //swaps top two elements
    virtual void swapTopTwo() = 0;
    //removes all instances of the specified entry
    virtual void remove(Type&) = 0;
    //checks value exist in the queue
    virtual int contains(Type&) = 0;
    //pushes all elements of entered queue
    virtual void pushAll(const MyQueue&) = 0;
    //checks if queue is sorted (descending)
    virtual bool isSorted() = 0;
    //removes bottom half of the queue
    virtual void removeBottomHalf() = 0;
    //reverses the top k elements
    virtual void reverseTopK(int&) = 0;
    //duplicates every element
    virtual void duplicateAll() = 0;

    //basic queue methods
    virtual Type dequeue() = 0;
    virtual Type peek() = 0;
    virtual void enqueue(Type&) = 0;
    virtual bool isEmpty() = 0;
    virtual int size() = 0;
    virtual void clear() = 0;

};
#endif