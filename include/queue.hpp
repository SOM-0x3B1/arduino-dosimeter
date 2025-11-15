#pragma once

#include <Arduino.h>

template <typename T, size_t C>
class Queue
{
private:
    T data[C];
    uintptr_t* head;

    size_t cap;
    size_t size;
    bool full;

public:
    Queue() {
        size = 0;
        full = false;
        cap = C;
        head = data;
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