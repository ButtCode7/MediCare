#ifndef STORAGE_H
#define STORAGE_H

#include <iostream>
#include <string>

using namespace std;

template <typename T>
class Storage {
private:
    T data[100];
    int count;

public:
    Storage() : count(0) {}

    bool add(const T& item) {
        if (count >= 100) return false;
        data[count++] = item;
        return true;
    }

    bool removeById(int id) {
        for (int i = 0; i < count; i++) {
            if (data[i].getId() == id) {
                for (int j = i; j < count - 1; j++) {
                    data[j] = data[j + 1];
                }
                count--;
                return true;
            }
        }
        return false;
    }

    T* findById(int id) {
        for (int i = 0; i < count; i++) {
            if (data[i].getId() == id) {
                return &data[i];
            }
        }
        return nullptr;
    }

    T* getAll() { 
        return data; 
    }
    int size() const { 
        return count; 
    }

    T& operator[](int index) { 
        return data[index]; 
    }
    const T& operator[](int index) const { 
        return data[index]; 
    }
};

#endif
