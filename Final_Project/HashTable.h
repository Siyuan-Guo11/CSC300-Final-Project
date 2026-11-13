#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <string>

class HashTable {
private:
    static const int CAPACITY = 101;

    struct Entry {
        std::string key;
        int value = -1;
        bool occupied = false;
    };

    Entry entries[CAPACITY];

    int hash(const std::string& key) const {
        unsigned int result = 0;

        for (char character : key) {
            result = (result * 31
                      + static_cast<unsigned char>(character)) % CAPACITY;
        }

        return static_cast<int>(result);
    }

public:
    // Insert a course code, or update its existing node index.
    // Return false if the table is full.
    bool insert(const std::string& key, int value) {
        int start = hash(key);

        for (int offset = 0; offset < CAPACITY; ++offset) {
            int index = (start + offset) % CAPACITY;

            if (!entries[index].occupied || entries[index].key == key) {
                entries[index].key = key;
                entries[index].value = value;
                entries[index].occupied = true;
                return true;
            }
        }

        return false;
    }

    // Return the node index, or -1 if the course code is absent.
    int find(const std::string& key) const {
        int start = hash(key);

        for (int offset = 0; offset < CAPACITY; ++offset) {
            int index = (start + offset) % CAPACITY;

            if (!entries[index].occupied) {
                return -1;
            }

            if (entries[index].key == key) {
                return entries[index].value;
            }
        }

        return -1;
    }
};

#endif