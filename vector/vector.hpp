#pragma once

/// @file unique_ptr.hpp
/// @brief An implementation of unique_ptr

#include <cassert>
#include <cstddef>
#include <initializer_list>
#include <memory>
#include <utility>

namespace bd {

template <typename T>
class Vector {
public:
    Vector() = default;

    explicit Vector(std::size_t size)
        : size_{ size }
        , capacity_{ size } {
        data_ = std::make_unique<T[]>(capacity_);
    }

    explicit Vector(std::size_t size, const T& value)
        : size_{ size }
        , capacity_{ size } {

        data_ = std::make_unique<T[]>(capacity_);

        for (std::size_t i{ 0UZ }; i < size_; ++i) {
            data_[i] = T(value);
        }
    }

    Vector(std::initializer_list<T> list)
        : size_{ list.size() }
        , capacity_{ list.size() } {

        data_ = std::make_unique<T[]>(capacity_);

        std::size_t i{ 0UZ };
        for (auto it = list.begin(); it != list.end(); it++) {
            data_[i] = std::move(*it);
            i++;
        }
    }

    // rule of five
    // copy
    // Vector(const my::Vector<T>& other);
    // my::Vector<T>& operator=(const my::Vector<T>& other);
    //
    // // move
    // Vector(my::Vector<T>&& other);
    // my::Vector<T>& operator=(my::Vector<T>&& other);

    ~Vector() = default;

    // element access
    const T& operator[](std::size_t idx) const { return data_[idx]; }

    T& operator[](std::size_t idx) { return data_[idx]; }

    const T& front() const { return data_[0]; }

    T& front() { return data_[0]; }

    const T& back() const { return data_[size_ - 1]; }

    T& back() { return data_[size_ - 1]; }

    const T* data() const { return data_.get(); }

    T* data() { return data_.get(); }

    // capacity
    [[nodiscard]] bool empty() const { return size_ == 0; }

    [[nodiscard]] std::size_t size() const { return size_; }

    [[nodiscard]] std::size_t max_size() const;

    void reserve(std::size_t new_capacity) {
        if (new_capacity <= capacity_) {
            return;
        }

        realloc(new_capacity);
    }

    [[nodiscard]] std::size_t capacity() const { return capacity_; }

    void shrink_to_fit() { realloc(size_); }

    // end of capacity

    // modifiers
    void clear() {
        if (size_ == 0) {
            return;
        }

        data_ = std::make_unique<T[]>(capacity_);
        size_ = 0;
    }

    // research iterators
    // void insert(std::iterator, const T& value);
    // void emplace();
    // void erase();
    void push_back(const T& value) {
        if (size_ == capacity_) {
            std::size_t new_capacity =
                (capacity_ == 0) ? base_capacity : capacity_ * capacity_multiplier;
            realloc(new_capacity);
        }
        // placement new
        data_[size_] = T(value);
        ++size_;
    }

    void pop_back() {
        if (size_ == 0) {
            return;
        }

        --size_;
    }

    void resize(std::size_t new_size) {
        if (size_ == new_size) {
            return;
        }

        if (size_ > new_size) {
            for (std::size_t i{ size_ }; i > new_size; --i) {
                pop_back();
            }
        } else {
            for (std::size_t i{ size_ }; i < new_size; ++i) {
                push_back(T());
            }
        }
    }

private:
    void realloc(std::size_t new_capacity) {
        std::unique_ptr<T[]> new_data = std::make_unique<T[]>(new_capacity);

        for (std::size_t i{}; i < size_; ++i) {
            new_data[i] = std::move(data_[i]);
        }
        capacity_ = new_capacity;
        data_ = std::move(new_data);
    }

    static constexpr std::size_t base_capacity{ 2 };
    static constexpr std::size_t capacity_multiplier{ 2 };

    std::unique_ptr<T[]> data_{ nullptr };
    std::size_t size_{ 0 };
    std::size_t capacity_{ 0 };
};

template <typename T>
bool operator==(const Vector<T>& lhs, const Vector<T>& rhs) {
    if (lhs.size() == rhs.size()) {
        for (std::size_t i{ 0uz }; i < lhs.size(); i++) {
            if (lhs[i] != rhs[i]) {
                return false;
            }
        }
        return true;
    }
    return false;
}

template <typename T>
bool operator!=(const Vector<T>& lhs, const Vector<T>& rhs) {
    if (lhs.size() == rhs.size()) {
        for (std::size_t i{ 0uz }; i < lhs.size(); i++) {
            if (lhs[i] != rhs[i]) {
                return true;
            }
        }
        return false;
    }
    return true;
}

template <typename T>
bool operator<(const Vector<T>& lhs, const Vector<T>& rhs) {
    if (lhs.size() == rhs.size()) {
        for (std::size_t i{ 0uz }; i < lhs.size(); i++) {
            if (lhs[i] < rhs[i]) {
                return true;
            }
        }
        return false;

    } else {
        return lhs.size() < rhs.size();
    }
}

template <typename T>
bool operator<=(const Vector<T>& lhs, const Vector<T>& rhs) {
    return lhs == rhs || lhs < rhs;
}

template <typename T>
bool operator>(const Vector<T>& lhs, const Vector<T>& rhs) {
    // if lhs is not less than rhs then it must be lhs >= rhs
    return !(lhs < rhs) && lhs != rhs;
}

template <typename T>
bool operator>=(const Vector<T>& lhs, const Vector<T>& rhs) {
    return !(lhs < rhs);
}

}; // namespace bd
