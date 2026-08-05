#include <iostream>
#include <vector>

int main()
{
    std::vector<int> nums = {3, 8, 5, 12, 7, 10};
    int sum = 0;
    for (int num : nums)
    {
        if (num % 2 == 0)
            sum += num;
    }
    std::cout << "sum:" << sum << std::endl;

    for (int &num : nums)
    {
        if (num % 2 != 0)
            num *= 2;
    }
    for (int num : nums)
    {
        std::cout << num << " ";
    }
    return 0;
}