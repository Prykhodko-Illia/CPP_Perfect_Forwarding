#pragma once
#include <cstdint>
#include <memory>
#include <optional>

template<
    class T,
    class Allocator = std::allocator<T>
> class my_unique_ptr
{
private:
    T* object_pointer = nullptr;

    my_unique_ptr(const my_unique_ptr& other) {}
    my_unique_ptr& operator=(const my_unique_ptr& other) {}
public:
    my_unique_ptr(T value) : object_pointer(&value) {}

    // rule of five
    ~my_unique_ptr()
    {
        delete object_pointer;
    }

    my_unique_ptr(my_unique_ptr&& other)
    {
        delete object_pointer;

        object_pointer = other.object_pointer;
        other.object_pointer = nullptr;
    }

    my_unique_ptr& operator=(my_unique_ptr&& other)
    {
        delete object_pointer;

        object_pointer = other.object_pointer;
        other.object_pointer = nullptr;

        return *this;
    }

    // operator*
    std::optional<T> operator*()
    {
        return (object_pointer != nullptr) ? *object_pointer : std::nullopt;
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
        delete object_pointer[];
        object_pointer = nullptr;
    }

    void reset(T* pointer)
    {
        delete object_pointer[];
        object_pointer = pointer;
    }
};
