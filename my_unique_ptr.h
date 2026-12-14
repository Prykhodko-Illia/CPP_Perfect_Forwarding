#pragma once
#include <memory>
#include <type_traits>
#include <utility>

template<
    class T,
    class Allocator = std::allocator<T>
> class my_unique_ptr
{
private:
    T* object_pointer = nullptr;

public:
    my_unique_ptr() = default;
    template<class U>
        requires (!std::is_same_v<std::remove_cvref_t<U>, my_unique_ptr>)
    my_unique_ptr(U&& value)
        : object_pointer(new T(std::forward<U>(value))) {}

    // rule of five
    ~my_unique_ptr()
    {
        delete object_pointer;
    }

    my_unique_ptr(const my_unique_ptr& other) = delete;
    my_unique_ptr& operator=(const my_unique_ptr& other) = delete;

    my_unique_ptr(my_unique_ptr&& other)
    {
        object_pointer = other.object_pointer;
        other.object_pointer = nullptr;
    }

    my_unique_ptr& operator=(my_unique_ptr&& other)
    {
        if (this != &other)
        {
            delete object_pointer;
            object_pointer = other.object_pointer;
            other.object_pointer = nullptr;
        }

        return *this;
    }

    // operator*
    T& operator*() const
    {
        return *object_pointer;
    }

    // get, detach, reset
    T* get() const
    {
        return object_pointer;
    }


    T* detach()
    {
        T* temporary = object_pointer;
        object_pointer = nullptr;

        return temporary;
    }


    void reset(std::nullptr_t = nullptr)
    {
        delete object_pointer;
        object_pointer = nullptr;
    }

    void reset(T* pointer)
    {
        if (pointer != object_pointer)
        {
            delete object_pointer;
            object_pointer = pointer;
        }
    }
};
