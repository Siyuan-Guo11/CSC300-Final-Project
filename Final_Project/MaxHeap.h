#ifndef MAX_HEAP_H
#define MAX_HEAP_H

class MaxHeap {
public:
    struct Item {
        int courseIndex;
        int priority;
    };

private:
    static const int CAPACITY = 100;

    Item items[CAPACITY];
    int count = 0;

    bool higherPriority(const Item& first, const Item& second) const {
        if (first.priority != second.priority) {
            return first.priority > second.priority;
        }

        return first.courseIndex < second.courseIndex;
    }

    void swapItems(int first, int second) {
        Item temporary = items[first];
        items[first] = items[second];
        items[second] = temporary;
    }

public:
    bool isEmpty() const {
        return count == 0;
    }

    bool insert(int courseIndex, int priority) {
        if (count == CAPACITY) {
            return false;
        }

        int current = count;
        items[current] = {courseIndex, priority};
        ++count;

        // Move the new item upward until the heap property is restored.
        while (current > 0) {
            int parent = (current - 1) / 2;

            if (!higherPriority(items[current], items[parent])) {
                break;
            }

            swapItems(current, parent);
            current = parent;
        }

        return true;
    }

    bool extractMax(Item& result) {
        if (isEmpty()) {
            return false;
        }

        result = items[0];
        --count;

        if (count == 0) {
            return true;
        }

        items[0] = items[count];
        int current = 0;

        // Move the replacement downward until the heap property is restored.
        while (true) {
            int left = current * 2 + 1;
            int right = current * 2 + 2;
            int largest = current;

            if (left < count
                && higherPriority(items[left], items[largest])) {
                largest = left;
            }

            if (right < count
                && higherPriority(items[right], items[largest])) {
                largest = right;
            }

            if (largest == current) {
                break;
            }

            swapItems(current, largest);
            current = largest;
        }

        return true;
    }
};

#endif