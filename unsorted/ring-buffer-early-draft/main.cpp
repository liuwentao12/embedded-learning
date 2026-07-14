#include<iostream>
using namespace std;
#define Capacity 8

class Ring_Buffer
{
private:
    int head=0,tail=0,count=0;
    int buffer[Capacity];
public:
    Ring_Buffer();
    ~Ring_Buffer();
    int push(int target);
    int pop(int& target);
    bool empty();
    bool full();
    int size();
    void state();
};

Ring_Buffer::Ring_Buffer()
{
}

Ring_Buffer::~Ring_Buffer()
{
}

void Ring_Buffer::state()
{
       
}
bool Ring_Buffer::empty()
{
    if (count)
    {
        return false;
    }
    return true;
}

bool Ring_Buffer::full()
{
    if (count==Capacity)
    {
        return true;
    }
    return false;
}

int Ring_Buffer::size()
{
    return count;
}

int Ring_Buffer::push(int target)
{
    if (full())
    {
        cout<<"is full"<<endl;
        return -1;
    }
    buffer[tail]=target;
    tail=(tail+1)%Capacity;
    count++;
    state();
    return 1;
}

int Ring_Buffer::pop(int& target)
{
    if (empty())
    {
        cout<<"is empty"<<endl;
        return -1;
    }
    buffer[head]=0;
    head=(head+1)%Capacity;
    count--;
    state();
    return 1;
}


int main(){

}