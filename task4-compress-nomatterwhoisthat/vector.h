#ifndef VECTOR_H
#define VECTOR_H

#include <iostream>

const int VEC_CAPACITY = 256;

template <typename T>
class Vector {
private:
    T* arr;
    int len;
    int cap;

    void resize();
public:
    Vector();
    Vector(int cap);
    ~Vector();

    void push(const T& elem);
    void erase(int ind);
    T pop();
    int size() const;
    T& operator[](int ind);
    const T& operator[](int ind) const;
};

template <typename T>
Vector<T>::Vector() : len(0), cap(VEC_CAPACITY) {
    arr = new T[cap]{T{}};
}

template <typename T>
Vector<T>::Vector(int cap) : len(0), cap(cap) {
    arr = new T[cap]{T{}};
}

template <typename T>
Vector<T>::~Vector() {
    delete[] arr;
}

template <typename T>
void Vector<T>::resize() {
    T* old = arr;
    cap *= 2;
    arr = new T[cap]{T{}};
    for (int i = 0; i < len; ++i) {
        arr[i] = old[i];
    }

    delete[] old;
}

template <typename T>
void Vector<T>::push(const T& elem) {
    if (len >= cap) {
        resize();
    }

    arr[len] = elem;
    ++len;
}

template <typename T>
T& Vector<T>::operator[](int ind) {
    return arr[ind];
}

template <typename T>
const T& Vector<T>::operator[](int ind) const {
    return arr[ind];
}

template <typename T>
T Vector<T>::pop() {
    if (len != 0) {
        return arr[--len];
    }
    return T{};
}

template <typename T>
int Vector<T>::size() const {
    return len;
}

template <typename T>
void Vector<T>::erase(int ind) {
    if (ind < 0 || ind >= len) {
        return;
    }

    for (int i = ind; i < len - 1; ++i) {
        arr[i] = arr[i + 1];
    }
    --len;
}

#endif
