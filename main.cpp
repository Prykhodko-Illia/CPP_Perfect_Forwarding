#include "utils.h"

class Test
{
public:
    Test(const std::string&)
    {
        printline("[Test] copy");
    }

    Test(std::string&&)
    {
        printline("[Test] move");
    }
};

int main()
{
    my_unique_ptr<int> int_ptr_a;
    int_ptr_a.reset(new int(42));

    printptr(int_ptr_a);

    my_unique_ptr<int> int_ptr_b = std::move(int_ptr_a);
    printptr(int_ptr_a);
    printptr(int_ptr_b);

    my_unique_ptr<int> int_ptr_c(67);
    printptr(int_ptr_c);

    printline("Test");
    std::string text = "some text";
    my_unique_ptr<Test> test_ptr_a(text);
    my_unique_ptr<Test> test_ptr_b(std::string("hi"));
    return 0;
}