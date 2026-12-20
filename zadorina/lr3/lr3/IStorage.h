#pragma once

#include <vector>
using namespace std;

class IStorage {
public:
    virtual ~IStorage() = default;
    virtual void Clear() = 0;
    virtual void Insert(double x, double y) = 0;
    virtual int Count() const = 0;
    virtual double GetX(int i) const = 0;
    virtual double GetY(int i) const = 0;
};

class ArrayStorage : public IStorage {
private:
    static const int MAXN = 1000;
    double xa[MAXN], ya[MAXN];
    int n;
public:
    ArrayStorage() : n(0) {}
    void Clear() override { n = 0; }
    void Insert(double x, double y) override {
        if (n >= MAXN) return;
        int pos = 0;
        while (pos < n && xa[pos] < x) pos++;
        if (pos == n || xa[pos] != x) {
            for (int i = n; i > pos; --i) {
                xa[i] = xa[i - 1];
                ya[i] = ya[i - 1];
            }
            n++;
            xa[pos] = x;
        }
        ya[pos] = y;
    }
    int Count() const override { return n; }
    double GetX(int i) const override { return xa[i]; }
    double GetY(int i) const override { return ya[i]; }
};

class VectorStorage : public IStorage {
private:
    vector<pair<double, double>> data;
public:
    void Clear() override { data.clear(); }
    void Insert(double x, double y) override {
        auto it = data.begin();
        while (it != data.end() && it->first < x) ++it;
        if (it == data.end() || it->first != x)
            data.insert(it, { x, y });
        else
            it->second = y;
    }
    int Count() const override { return static_cast<int>(data.size()); }
    double GetX(int i) const override { return data[i].first; }
    double GetY(int i) const override { return data[i].second; }
};