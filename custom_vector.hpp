#pragma once

#include <iostream>
#include <memory>
#include <cassert>
#include <utility>
#include <stdexcept>
#include <cstddef>
#include <algorithm>
#include <type_traits>
#include <limits>

template<typename T>
class CustomVector {
public:
    CustomVector() noexcept = default;

    CustomVector(const CustomVector& new_item) {
        reserve(new_item.capacity());

        size_t i = 0;
        try {
            while (i < new_item.size()) {
                emplace_back(new_item.at(i));
                ++i;
            }
        } catch(...) {
            clear();
            m_allocator.deallocate(m_data, m_capacity);
            throw;
        }
    }

    CustomVector& operator=(const CustomVector& new_item) {
        if (this == &new_item)
            return *this;

        reserve(new_item.size());

        size_t i = 0;
        while (i < m_size && i < new_item.size()) {
            replace(i, new_item.at(i));
            ++i;
        }

        while (m_size < new_item.size()) {
            emplace_back(new_item.at(i));
            ++i;
        }

        while (m_size > new_item.size()) {
            pop_back();
        }

        return *this;
    }


    CustomVector(CustomVector&& new_item) noexcept {
        m_size = new_item.size();
        m_capacity = new_item.capacity();
        m_data = new_item.data();

        new_item.m_size = 0;
        new_item.m_capacity = 0;
        new_item.m_data = nullptr;
    }

    CustomVector& operator=(CustomVector&& new_item) noexcept {
        if (this == &new_item)
            return *this;

        clear();

        if (m_data != nullptr)
            m_allocator.deallocate(m_data, m_capacity);


        m_size = new_item.size();
        m_capacity = new_item.capacity();
        m_data = new_item.data();

        new_item.m_size = 0;
        new_item.m_capacity = 0;
        new_item.m_data = nullptr;
        return *this;

    }

    size_t size() const noexcept
    {
        return m_size;
    }

    size_t capacity() const noexcept
    {
        return m_capacity;
    }

    bool empty() const noexcept
    {
        return m_size == 0;
    }

    const T& at(size_t i) const {
        if (i >= m_size) {
            throw std::out_of_range("Index out of bounds");;
        }

        return m_data[i];
    }

    T& at(size_t i) {
        if (i >= m_size) {
            throw std::out_of_range("Index out of bounds");;
        }

        return m_data[i];
    }

    void reserve(size_t n)
    {
        if (n > max_size())
        {
            throw std::length_error("Maximum capacity exceeded");
        }

        if (n <= m_capacity) return;

        T* temp = m_allocator.allocate(n);

        if (m_data != nullptr)
        {
            
            size_t i = 0;
            try {
                while (i < m_size)
                {
                    std::construct_at(temp + i, std::move_if_noexcept(m_data[i]));
                    i++;
                }
            }
            catch(...)
            {
                for (size_t j = 0; j < i; ++j)
                {
                    std::destroy_at(temp + j);
                }

                m_allocator.deallocate(temp, n);
                throw;
            }

            for (size_t i = 0; i < m_size; ++i)
            {
                std::destroy_at(m_data + i);
            }

            m_allocator.deallocate(m_data, m_capacity);
        }

        m_data = temp;
        m_capacity = n;
    }

    void push_back(const T& item)
    {
        emplace_back(item);
    }

    void push_back(T&& item)
    {
        emplace_back(std::move(item));
    }

    template<typename... Args>
    T& emplace_back(Args&&... args)
    {
        if (m_size == m_capacity) {
            grow_and_emplace_back(std::forward<Args>(args)...);

        } else {
            std::construct_at(m_data + m_size, std::forward<Args>(args)...);
            ++m_size;
        }
        return m_data[m_size - 1];
    }

    template<typename... Args>
    void replace(size_t index, Args&&... args)
    {
        if (index >= m_size) {
            throw std::out_of_range("Index out of range");
        }

        T replacement(std::forward<Args>(args)...);
        std::swap(m_data[index], replacement);
    }

    const T& front() const {
        return at(0);
    }

    T& front() {
        return at(0);
    }

    const T& back() const {
        return at(m_size - 1);
    }
    T& back() {
        return at(m_size - 1);
    }

    const T* data() const {
        return m_data;
    }

    T* data() {
        return m_data;
    }

    const T& operator[](size_t i) const noexcept {
        return m_data[i];
    }

    T& operator[](size_t i) noexcept {
        return m_data[i];
    }

    void clear() {
        for (size_t i = 0; i < m_size; ++i)
        {
            std::destroy_at(m_data + i);
        }

        m_size = 0;
    }

    void pop_back() {
        if (m_size == 0) {
            throw std::out_of_range("Index out of range");
        }

        std::destroy_at(m_data + --m_size);
    }

    T* begin() noexcept {
        return m_data;
    }

    T* end() noexcept {
        return m_data + m_size;
    }

    const T* begin() const noexcept {
        return m_data;
    }

    const T* end() const noexcept {
        return m_data + m_size;
    }

    const T* cbegin() const noexcept {
        return m_data;
    }

    const T* cend() const noexcept {
        return m_data + m_size;
    }

    size_t max_size() const noexcept
    {
        return std::min(
            std::allocator_traits<std::allocator<T>>::max_size(m_allocator),
            static_cast<size_t>(std::numeric_limits<std::ptrdiff_t>::max())
        );
    }

    ~CustomVector()
    {
        clear();

        if (m_data != nullptr)
            m_allocator.deallocate(m_data, m_capacity);
    }

private:
    std::allocator<T> m_allocator;
    T* m_data = nullptr;
    size_t m_size = 0;
    size_t m_capacity = 0;

    template <typename... Args>
    void grow_and_emplace_back(Args&&... args)
    {
        size_t limit = max_size();

        if (m_capacity >= limit)
        {
            throw std::length_error("Maximum capacity exceeded");
        }

        size_t new_capacity;
        if (m_capacity == 0) {
            new_capacity = 1;
        }
        else if (m_capacity > limit / 2) {
            new_capacity = limit;
        }
        else {
            new_capacity = m_capacity * 2;
        }

        T* temp = m_allocator.allocate(new_capacity);
        try {
            std::construct_at(temp + m_size, std::forward<Args>(args)...);
        } catch(...) {
            m_allocator.deallocate(temp, new_capacity);
            throw;
        }

        if (m_data != nullptr) {
            size_t i = 0;
            try {
                while (i < m_size)
                {
                    std::construct_at(temp + i, std::move_if_noexcept(m_data[i]));
                    i++;
                }
            }
            catch(...)
            {
                for (size_t j = 0; j < i; ++j)
                {
                    std::destroy_at(temp + j);
                }
                
                std::destroy_at(temp + m_size);
                m_allocator.deallocate(temp, new_capacity);
                throw;
            }

            for (size_t i = 0; i < m_size; ++i)
            {
                std::destroy_at(m_data + i);
            }

            m_allocator.deallocate(m_data, m_capacity);
        }

        m_data = temp;
        m_capacity = new_capacity;
        ++m_size;
    }
};
