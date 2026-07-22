#include <iostream>
#include <memory>
using namespace std;

struct Student
{
    string name;
    int age;
    Student(string n, int a):name(n), age(a){};

    ~Student(){cout << "Student "<< name <<"out" <<endl;}
};

int main()
{
    unique_ptr<Student> stu = make_unique<Student>("张三",18);

    cout<< stu->name << " "<<stu->age <<endl;

    unique_ptr<Student> stu1 = make_unique<Student>("王五", 19);
    // 所有权转移，stu1 变为空指针，stu2 接管资源
    unique_ptr<Student> stu2 = move(stu1);
    
    if (!stu1)cout << "stu1 已空，失去所有权" << endl;
    cout << stu2->name << endl;
    return 0;
}
