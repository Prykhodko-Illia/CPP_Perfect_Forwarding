#include "utils.h"

int main()
{
    my_unique_ptr<int> my_ptr_a;
    my_ptr_a.reset(new int(42));

    printptr(my_ptr_a);

    my_unique_ptr<int> my_ptr_b = std::move(my_ptr_a);
    printptr(my_ptr_a);
    printptr(my_ptr_b);

    my_unique_ptr<int> my_ptr_c(67);
    printptr(my_ptr_c);
    return 0;
}