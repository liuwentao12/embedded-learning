#include <iostream>
#include <string>

class Base
{
public:
    virtual void show(int value)
    {
        std::cout << "Base show(int):" << value << std::endl;
    }
    void show(double value)
    {
        std::cout << "Base show(double):" << value << std::endl;
    }
};

class Derived : public Base
{
public:
    using Base::show;
    void show(int value) override
    {
        std::cout << "Derived::show(int):" << value << std::endl;
    }
};

class A
{
public:
    virtual ~A() = default;

    virtual void g() const
    {
        std::cout << "A::g\n";
    }

    void call_f() const
    {
        f(); // 通过公开接口调用私有虚函数
    }

private:
    virtual void f() const
    {
        std::cout << "A::f\n";
    }
};

class B : public A
{
public:
    void g() const override
    {
        std::cout << "B::g\n";
    }

private:
    void f() const override
    {
        std::cout << "B::f\n";
    }
};

int main()
{
    A a;
    a.call_f(); // A::f
    B b;
    A &base = b;   // 用基类引用观察一个派生类对象
    base.g();      // B::g
    base.call_f(); // B::f

    std::cout << "-------------\n";
    Derived obj;
    obj.show(10);
    obj.show(3.14);

    return 0;
}
