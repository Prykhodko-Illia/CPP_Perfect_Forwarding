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

    [[no_unique_address]] Allocator m_allocator;
    using traits = std::allocator_traits<Allocator>;

    void alloc(T object)
    {
        object_pointer = traits::allocate(m_allocator, 1);
        traits::construct(m_allocator, object_pointer);
        *object_pointer = object;
    }

    void alloc(T* ptr)
    {
        object_pointer = traits::allocate(m_allocator, 1);
        traits::construct(m_allocator, object_pointer);
        object_pointer = ptr;
    }

    void destroy()
    {
        if (object_pointer != nullptr)
        {
            traits::destroy(m_allocator, object_pointer);
            traits::deallocate(m_allocator, object_pointer, 1);
        }
    }
public:
    my_unique_ptr() = default;

    template<class U>
        requires (!std::is_same_v<std::remove_cvref_t<U>, my_unique_ptr>)
    my_unique_ptr(U&& value)
        : object_pointer(alloc(T(std::forward<U>(value)))) {}

    // rule of five
    ~my_unique_ptr()
    {
        destroy();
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
            destroy();
            alloc(other.object_pointer);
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
        destroy();
        object_pointer = nullptr;
    }

    void reset(T* pointer)
    {
        if (pointer != object_pointer)
        {
            destroy();
            object_pointer = pointer;
        }
    }
};
