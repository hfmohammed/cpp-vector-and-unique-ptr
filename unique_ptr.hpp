#pragma once

#include <iostream>
#include <utility>
#include <string>
#include <cassert>
#include <concepts>
#include <type_traits>

template <typename T>
class UniquePtr {
public:
    UniquePtr() noexcept = default;

    explicit UniquePtr(T* rawPtr) noexcept // done
        : m_data(rawPtr)
    {
    }

    explicit UniquePtr(const T& item) // done
        : m_data(new T{item})
    {
    }

    UniquePtr(UniquePtr&& other) noexcept // done
        : m_data(other.release())
    {
    }

    UniquePtr(const UniquePtr&) = delete; // copy constructor

    T* get() const noexcept // done
    {
        return m_data;
    }

    T* release() noexcept // done
    {
        T* temp = m_data;
        m_data = nullptr;
        return temp;
    }

    template <typename U>
    requires std::same_as<U, T>
    UniquePtr& operator=(U* rawPtr) noexcept // done
    {
        reset(rawPtr);
        return *this;
    }

    template <typename U>
    requires std::same_as<U, T>
    UniquePtr& operator=(const U& item) // done
    {
        reset(new T{item});
        return *this;
    }


    UniquePtr& operator=(UniquePtr&& new_val) noexcept // done
    {
        reset(new_val.release());
        return *this;
    }

    void reset(T* replacement = nullptr) noexcept
    {
        if (m_data == replacement) return;
        delete m_data;
        m_data = replacement;
    }


    UniquePtr& operator=(const UniquePtr&) = delete; // done

    T& operator*() const noexcept {
        return *m_data;
    }

    T* operator->() const noexcept {
        return m_data;
    }

    explicit operator bool() const noexcept {
        return m_data != nullptr;
    }


    ~UniquePtr() noexcept {
        delete m_data;
    }

private:
    T* m_data = nullptr;
};
