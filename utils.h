#pragma once
#include <iostream>

#include "my_unique_ptr.h"

template<typename T>
void printline(const T& out)
{
    std::cout << out << std::endl;
}

template<typename T>
void printptr(const my_unique_ptr<T>& ptr)
{
    ptr.get() == nullptr ? printline("nullptr") : printline(*ptr);
}