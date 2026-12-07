#include "Vector.h"

void Vector::copyFrom(const Vector& other) {
    sz = other.sz;
    data = new int[sz];
    std::copy(other.data, other.data + sz, data);
}


Vector::Vector() : data(nullptr), sz(0) {}

Vector::Vector(size_t size) : data(new int[size]()), sz(size) {}

Vector::Vector(size_t size, int value) : data(new int[size]), sz(size) {
    std::fill(data, data + sz, value);
}

Vector::Vector(std::initializer_list<int> init) : data(new int[init.size()]), sz(init.size()) {
    std::copy(init.begin(), init.end(), data);
}

Vector::Vector(const Vector& other) : data(nullptr), sz(0) {
    copyFrom(other);
}

Vector::Vector(Vector&& other) noexcept : data(other.data), sz(other.sz) {
    other.data = nullptr;
    other.sz = 0;
}

Vector::~Vector() {
    delete[] data;
}

Vector& Vector::operator=(const Vector& other) {
    if (this != &other) {
        Vector tmp(other);
        std::swap(data, tmp.data);
        std::swap(sz, tmp.sz);
    }
    return *this;
}

Vector& Vector::operator=(Vector&& other) noexcept {
    if (this != &other) {
        delete[] data;
        data = other.data;
        sz = other.sz;
        other.data = nullptr;
        other.sz = 0;
    }
    return *this;
}

int& Vector::operator[](size_t index) {
    if (index >= sz) {
        throw std::out_of_range("Index out of range");
    }
    return data[index];
}

const int& Vector::operator[](size_t index) const {
    if (index >= sz) {
        throw std::out_of_range("Index out of range");
    }
    return data[index];
}

size_t Vector::operator()() const {
    return sz;
}

std::ostream& operator<<(std::ostream& os, const Vector& vec) {
    os << "[";
    for (size_t i = 0; i < vec.sz; ++i) {
        os << vec.data[i];
        if (i + 1 < vec.sz) os << ", ";
    }
    os << "]";
    return os;
}

std::istream& operator>>(std::istream& is, Vector& vec) {
    size_t n;
    std::cout << "¬ведите количество элементов: ";
    is >> n;
    vec = Vector(n);
    std::cout << "¬ведите " << n << " целых чисел: ";
    for (size_t i = 0; i < n; ++i) {
        is >> vec.data[i];
    }
    return is;
}