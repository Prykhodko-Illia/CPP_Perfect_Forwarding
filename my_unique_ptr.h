#pragma once
#include <cstdint>
#include <memory>

template<
    class T,
    class Allocator = std::allocator<T>
> class my_unique_ptr
{
private:
    T* object_pointer = nullptr;
    uint32_t references{};
public:
    my_unique_ptr() = default;



    // rule of five
    ~my_unique_ptr() {};

    my_unique_ptr(const my_unique_ptr& other) {}
    my_unique_ptr& operator=(const my_unique_ptr& other) {}

    my_unique_ptr(my_unique_ptr&& other) {}
    my_unique_ptr& operator=(my_unique_ptr&& other) {}

    // operator*
    my_unique_ptr& operator*(my_unique_ptr&& other) {}

    // get, detach, reset
    T* get() const {}

    T* detach() {}
    void reset() {}
};
