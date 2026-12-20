#ifndef DYNAMIC_ARRAY_HPP
#define DYNAMIC_ARRAY_HPP

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <utility>

template <typename T>
class DynamicArray {
public:
    // Default constructor
    DynamicArray() noexcept : data_(nullptr), size_(0), capacity_(0) {}

    // Parameterized constructor
    explicit DynamicArray(std::size_t count, const T& value = T{})
        : data_(count > 0 ? new T[count] : nullptr),
          size_(count),
          capacity_(count) {
        std::fill_n(data_, size_, value);
    }

    // 1. Destructor
    ~DynamicArray() noexcept {
        delete[] data_;
    }

    // 2. Copy constructor (deep copy)
    DynamicArray(const DynamicArray& other)
        : data_(other.size_ > 0 ? new T[other.size_] : nullptr),
          size_(other.size_),
          capacity_(other.size_) {
        std::copy_n(other.data_, size_, data_);
    }

    // 3. Copy assignment operator (copy-and-swap for strong exception safety & self-assignment safety)
    DynamicArray& operator=(const DynamicArray& other) {
        if (this != &other) {
            DynamicArray temp(other);
            swap(temp);
        }
        return *this;
    }

    // 4. Move constructor (noexcept, steals pointer & nulls source)
    DynamicArray(DynamicArray&& other) noexcept
        : data_(std::exchange(other.data_, nullptr)),
          size_(std::exchange(other.size_, 0)),
          capacity_(std::exchange(other.capacity_, 0)) {}

    // 5. Move assignment operator (noexcept, self-move safe)
    DynamicArray& operator=(DynamicArray&& other) noexcept {
        if (this != &other) {
            delete[] data_;
            data_ = std::exchange(other.data_, nullptr);
            size_ = std::exchange(other.size_, 0);
            capacity_ = std::exchange(other.capacity_, 0);
        }
        return *this;
    }

    void swap(DynamicArray& other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }

    void push_back(const T& value) {
        ensure_capacity(size_ + 1);
        data_[size_++] = value;
    }

    void push_back(T&& value) {
        ensure_capacity(size_ + 1);
        data_[size_++] = std::move(value);
    }

    T& at(std::size_t index) {
        if (index >= size_) {
            throw std::out_of_range("DynamicArray::at: index out of range");
        }
        return data_[index];
    }

    const T& at(std::size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("DynamicArray::at: index out of range");
        }
        return data_[index];
    }

    T& operator[](std::size_t index) noexcept { return data_[index]; }
    const T& operator[](std::size_t index) const noexcept { return data_[index]; }

    std::size_t size() const noexcept { return size_; }
    std::size_t capacity() const noexcept { return capacity_; }
    bool empty() const noexcept { return size_ == 0; }
    T* data() noexcept { return data_; }
    const T* data() const noexcept { return data_; }

private:
    void ensure_capacity(std::size_t min_capacity) {
        if (min_capacity <= capacity_) {
            return;
        }
        std::size_t new_capacity = capacity_ == 0 ? 4 : capacity_ * 2;
        if (new_capacity < min_capacity) {
            new_capacity = min_capacity;
        }
        T* new_data = new T[new_capacity];
        for (std::size_t i = 0; i < size_; ++i) {
            new_data[i] = std::move(data_[i]);
        }
        delete[] data_;
        data_ = new_data;
        capacity_ = new_capacity;
    }

    T* data_;
    std::size_t size_;
    std::size_t capacity_;
};

#endif  // DYNAMIC_ARRAY_HPP
