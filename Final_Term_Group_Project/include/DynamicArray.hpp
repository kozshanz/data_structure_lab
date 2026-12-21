#ifndef DYNAMIC_ARRAY_HPP
#define DYNAMIC_ARRAY_HPP

#include <stdexcept>

/**
 * Custom dynamic array implementation (replaces std::vector for core structures).
 */
template <typename T>
class DynamicArray {
private:
    T* data_;
    int size_;
    int capacity_;

    void resize(int newCap) {
        T* newData = new T[newCap];
        for (int i = 0; i < size_; ++i) {
            newData[i] = data_[i];
        }
        delete[] data_;
        data_ = newData;
        capacity_ = newCap;
    }

public:
    DynamicArray() : data_(nullptr), size_(0), capacity_(0) {}

    explicit DynamicArray(int initialCapacity) : data_(nullptr), size_(0), capacity_(0) {
        if (initialCapacity > 0) {
            data_ = new T[initialCapacity];
            capacity_ = initialCapacity;
        }
    }

    DynamicArray(const DynamicArray& other) : data_(nullptr), size_(0), capacity_(0) {
        if (other.size_ > 0) {
            capacity_ = other.size_;
            data_ = new T[capacity_];
            size_ = other.size_;
            for (int i = 0; i < size_; ++i) {
                data_[i] = other.data_[i];
            }
        }
    }

    DynamicArray& operator=(const DynamicArray& other) {
        if (this == &other) {
            return *this;
        }
        T* newData = nullptr;
        if (other.size_ > 0) {
            newData = new T[other.size_];
            for (int i = 0; i < other.size_; ++i) {
                newData[i] = other.data_[i];
            }
        }
        delete[] data_;
        data_ = newData;
        size_ = other.size_;
        capacity_ = other.size_;
        return *this;
    }

    ~DynamicArray() {
        delete[] data_;
    }

    void push_back(const T& value) {
        if (size_ == capacity_) {
            int newCap = (capacity_ == 0) ? 4 : capacity_ * 2;
            resize(newCap);
        }
        data_[size_++] = value;
    }

    void pop_back() {
        if (size_ > 0) {
            --size_;
        }
    }

    T& operator[](int index) {
        if (index < 0 || index >= size_) {
            throw std::out_of_range("DynamicArray index out of range");
        }
        return data_[index];
    }

    const T& operator[](int index) const {
        if (index < 0 || index >= size_) {
            throw std::out_of_range("DynamicArray index out of range");
        }
        return data_[index];
    }

    T& back() {
        if (size_ == 0) {
            throw std::out_of_range("DynamicArray is empty");
        }
        return data_[size_ - 1];
    }

    const T& back() const {
        if (size_ == 0) {
            throw std::out_of_range("DynamicArray is empty");
        }
        return data_[size_ - 1];
    }

    int size() const { return size_; }
    bool empty() const { return size_ == 0; }

    void clear() {
        size_ = 0;
    }

    void reserve(int newCap) {
        if (newCap > capacity_) {
            resize(newCap);
        }
    }
};

#endif // DYNAMIC_ARRAY_HPP
