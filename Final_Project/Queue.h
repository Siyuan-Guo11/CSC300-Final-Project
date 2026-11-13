#ifndef QUEUE_H
#define QUEUE_H

class Queue {
private:
    static const int CAPACITY = 100;

    int data[CAPACITY] = {};
    int frontIndex = 0;
    int rearIndex = 0;
    int count = 0;

public:
    bool isEmpty() const {
        return count == 0;
    }

    bool enqueue(int value) {
        if (count == CAPACITY) {
            return false;
        }

        data[rearIndex] = value;
        rearIndex = (rearIndex + 1) % CAPACITY;
        ++count;
        return true;
    }

    bool dequeue(int& value) {
        if (isEmpty()) {
            return false;
        }

        value = data[frontIndex];
        frontIndex = (frontIndex + 1) % CAPACITY;
        --count;
        return true;
    }
};

#endif