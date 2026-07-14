#include<iostream>
#include <vector>


int main()
{
    std::vector<int> v={1,2,3};
    std::cout<<typeid(v.size()).name()<<std::endl;//m 就代表 size_t    m不是变量名，只是代号

    size_t a=0;
    std::cout<<--a<<std::endl;

    static double array[7] = {3100, 3100, 3100, 3100, 3100, 3100, 3100};

     size_t size = sizeof(array);

     std::cout<<size<<std::endl;
}