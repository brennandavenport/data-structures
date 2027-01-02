#pragma once

/// @file vector.hpp
/// @brief An implementation of std::vector

#include <cassert>
#include <cstddef>
#include <initializer_list>
#include <memory>

namespace bd {

template <typename T, typename Allocator = std::allocator<T>>
class Vector {
public:
    // Member Types
    using value_type = T;
    using allocator_type = Allocator;
    using size_type = allocator_type::size_type;
    using difference_type = allocator_type::difference_type;
    using reference = value_type&;
    using const_reference = const value_type&;
    using pointer = allocator_type::pointer;
    using const_pointer = allocator_type::const_pointer;
    using iterator = pointer;
    using const_iterator = const_pointer;
    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;

    Vector()
        : Vector(allocator_type()) {};

    explicit Vector(const allocator_type& alloc = allocator_type());

    explicit Vector(size_type size);

    explicit Vector(size_type size, const_reference value);

    Vector(std::initializer_list<value_type> ilist);

    Vector(const Vector& other);

    Vector(Vector&& other) noexcept;

    ~Vector();

    auto operator=(const Vector& other) -> Vector&;

    auto operator=(Vector&& other) noexcept -> Vector&;

    auto operator=(std::initializer_list<value_type> ilist) -> Vector&;

    auto assign(size_type size, const_reference value) -> void;

    template <typename InputIt>
    auto assign(InputIt first, InputIt last) -> void;

    auto assign(std::initializer_list<value_type> ilist) -> void;

    // assign_range TODO...

    auto get_allocator() const -> allocator_type;

    ////////////////////////////////////////////////////////////////////////////////
    // -------------------------------- element access -------------------------- //
    ////////////////////////////////////////////////////////////////////////////////
    auto at(size_type index) -> reference;

    auto at(size_type index) const -> const_reference;

    auto operator[](size_type index) const -> const_reference;

    auto operator[](std::size_t idx) -> reference;

    auto front() const -> const_reference;

    auto front() -> reference;

    auto back() const -> const_reference;

    auto back() -> reference;

    auto data() const -> const_pointer;

    auto data() -> pointer;

    ////////////////////////////////////////////////////////////////////////////////
    // -------------------------------- Iterators ------------------------------- //
    ////////////////////////////////////////////////////////////////////////////////

    auto begin() noexcept -> iterator;

    auto begin() const noexcept -> const_iterator;

    auto cbegin() const noexcept -> const_iterator;

    auto end() noexcept -> iterator;

    auto end() const noexcept -> const_iterator;

    auto cend() const noexcept -> const_iterator;

    auto rbegin() noexcept -> reverse_iterator;

    auto rbegin() const noexcept -> const_reverse_iterator;

    auto crbegin() const noexcept -> const_reverse_iterator;

    auto rend() noexcept -> reverse_iterator;

    auto rend() const noexcept -> const_reverse_iterator;

    auto crend() const noexcept -> const_reverse_iterator;

    ////////////////////////////////////////////////////////////////////////////////
    // -------------------------------- Capacity -------------------------------- //
    ////////////////////////////////////////////////////////////////////////////////

    [[nodiscard]]
    auto empty() const noexcept -> bool;

    [[nodiscard]]
    auto size() const noexcept -> size_type;

    [[nodiscard]]
    auto max_size() const noexcept -> size_type;

    auto reserve(size_type new_cap) -> void;

    [[nodiscard]]
    auto capacity() const -> size_type;

    auto shrink_to_fit() -> void;

    ////////////////////////////////////////////////////////////////////////////////
    // -------------------------------- Modifiers ------------------------------- //
    ////////////////////////////////////////////////////////////////////////////////

    auto clear() noexcept -> void;

    auto insert(const_iterator pos, const_reference value) -> iterator;

    auto insert(const_iterator pos, value_type&& value) -> iterator;

    auto insert(const_iterator pos, size_type count, const_reference value) -> iterator;

    template <typename InputIt>
    auto insert(const_iterator pos, InputIt first, InputIt last) -> iterator;

    auto insert(const_iterator pos, std::initializer_list<value_type> ilist) -> iterator;

    // auto insert_range() TODO...

    template <typename... Args>
    auto emplace(const_iterator pos, Args&&... args) -> iterator;

    auto erase(const_iterator pos) -> iterator;

    auto erase(const_iterator first, const_iterator last) -> iterator;

    auto push_back(const_reference value) -> void;

    auto push_back(value_type&& value) -> void;

    template <typename... Args>
    auto emplace_back(Args&&... args) -> reference;

    // auto append_range() TODO...

    auto pop_back() -> void;

    auto resize(size_type count) -> void;

    auto resize(size_type count, const_reference value) -> void;

    auto swap(Vector& other) noexcept -> void;

private:
    pointer start_;
    pointer last_;
    pointer end_;
};

////////////////////////////////////////////////////////////////////////////////
// -------------------------------- Non-Member ------------------------------ //
////////////////////////////////////////////////////////////////////////////////
template <typename T, typename Allocator>
constexpr auto operator==(const bd::Vector<T, Allocator>& lhs, const bd::Vector<T, Allocator>& rhs)
    -> bool;

template <typename T, typename Allocator>
constexpr auto operator<=>(const bd::Vector<T, Allocator>& lhs,
                           const bd::Vector<T, Allocator>& rhs);

// template specialization for std::swap(bd::Vector);
// template specialization for std::erase(bd::Vector);
// template specialization for std::erase_if(bd::Vector);
// template specialization for std::print(bd::Vector);

}; // namespace bd

////////////////////////////////////////////////////////////////////////////////
// ---------------------------- Implementation ------------------------------ //
////////////////////////////////////////////////////////////////////////////////
