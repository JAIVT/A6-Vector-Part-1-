#pragma once

#include <algorithm>
#include <stdexcept>
namespace dsa {

template <typename T>
class Vector {
private:
    int cap{0};
    int sz{0};
    T* data{nullptr};

    void reallocate(int new_cap) {
        if (new_cap == cap) return;
        T* temp = (new_cap > 0) ? new T[new_cap] : nullptr;
        for (int k = 0; k < sz; ++k) temp[k] = data[k];
        delete[] data;
        data = temp;
        cap  = new_cap;
    }

public:
    Vector() = default;

    int capacity() const { return cap; }
    int size() const { return sz; }
    bool empty() const { return sz == 0; }

    const T& operator[](int i) const { return data[i]; }
    T& operator[](int i) { return data[i]; }

    const T& at(int i) const {
        if (i < 0 || i >= sz) throw std::out_of_range("Invalid Index");
        return data[i];
    }
    T& at(int i) {
        if (i < 0 || i >= sz) throw std::out_of_range("Invalid Index");
        return data[i];
    }

    const T& front() const { return data[0]; }
    T& front() { return data[0]; }

    const T& back() const { return data[sz - 1]; }
    T& back() { return data[sz - 1]; }

    void push_back(const T& elem) {
        if (sz == cap) reserve(std::max(1, 2 * cap));
        data[sz] = elem;
        ++sz;
    }

    void pop_back() {
        --sz;
        shrink();
    }

    void insert(int i, const T& elem) {
        if (sz == cap) reserve(std::max(1, 2 * cap));
        for (int k = sz - 1; k >= i; --k) data[k + 1] = data[k];
        data[i] = elem;
        ++sz;
    }

    void erase(int i) {
        for (int k = i + 1; k <= sz - 1; ++k) data[k - 1] = data[k];
        --sz;
        shrink();
    }

    void reserve(int minimum) {
        if (cap < minimum) {
            T* new_array = new T[minimum];
            for (int k = 0; k < sz; ++k) new_array[k] = data[k];
            delete[] data;
            data = new_array;
            cap = minimum;
        }
    }

    void shrink() {
        if (cap > 0 && sz <= cap / 4) {
            int new_cap = std::max(1, cap / 2);
            reallocate(new_cap);
        }
    }

    void shrink_to_fit() {
        if (cap > sz) {
            int new_cap = std::max(1, sz);
            reallocate(new_cap);
        }
    }
};

}
