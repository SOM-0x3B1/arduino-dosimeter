#pragma once

#include <Arduino.h>

template <typename T>
class Queue
{
private:
    T* data;
    uintptr_t* head;

    size_t cap;
    size_t size;
    bool full;

public:
    Queue(size_t capacity) {
        size = 0;
        full = false;
        cap = capacity;
        data = new T(capacity);
        head = data;
    }
    ~Queue() {
        delete data;
    }


    size_t getCapacity() { return cap; }
    size_t getSize() { return size; }
    bool isReady() { return full; }


    void add(T value) {
        *head = value;
        head++;
        if (head > data + cap - 1)
        {
            head = data;
            full = true;
        }

        if (!full)
            size++;
    }


    T operator[](uintptr_t i) {
        return data[i];
    }
};