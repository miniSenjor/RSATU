#pragma once
#include <iostream>
class Vector {
private:
    int* data;
    size_t sz;

    void copyFrom(const Vector& other);

public:
    Vector();

    Vector(size_t size);

    Vector(size_t size, int value);

    Vector(std::initializer_list<int> init);

    Vector(const Vector& other);

    Vector(Vector&& other) noexcept;

    ~Vector();

    Vector& operator=(const Vector& other);

    Vector& operator=(Vector&& other) noexcept;

    int& operator[](size_t index);

    const int& operator[](size_t index) const;

    size_t operator()() const;

    friend std::ostream& operator<<(std::ostream& os, const Vector& vec);

    friend std::istream& operator>>(std::istream& is, Vector& vec);

    class iterator {
    private:
        int* ptr;
    public:
        iterator(int* p = nullptr) : ptr(p) {}

        int& operator*() { return *ptr; }
        const int& operator*() const { return *ptr; }

        iterator& operator++() {
            ++ptr;
            return *this;
        }
        iterator operator++(int) {
            iterator tmp = *this;
            ++ptr;
            return tmp;
        }

        iterator& operator--() {
            --ptr;
            return *this;
        }
        iterator operator--(int) {
            iterator tmp = *this;
            --ptr;
            return tmp;
        }

        bool operator==(const iterator& other) const { return ptr == other.ptr; }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }

        int* getPtr() const { return ptr; }
    };

    iterator begin() { return iterator(data); }
    iterator end() { return iterator(data + sz); }
};