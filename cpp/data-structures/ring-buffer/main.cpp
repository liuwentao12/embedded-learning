#include<iostream>
#include<cstdint>
#include <thread>   // 必须包含：用于开启线程
#include <chrono>   // 必须包含：用于延时
#include <atomic>   // 建议包含：用于线程安全的标志位
template <typename T, size_t SIZE>

class RingBuffer
{
private:
    /* data */
    T buffer[SIZE];
    size_t head;
    size_t tail;
public:
    // 构造函数：创建对象时，自动把 head 和 tail 都设为 0
    RingBuffer():head(0),tail(0){}

    //向缓冲区存入数据
    bool push(T item){
        size_t next=(head+1)%SIZE;
        if (next==tail)
        {
            return false;//传感器满了
        }
        buffer[head]=item;
        head=next;
        return true;
    }

    //取出数据
    bool pop(T& item){
        if (head==tail)
        {
            return false;//缓冲区空了
        }
        item=buffer[tail];
        tail=(tail+1)%SIZE;
        return true;
    }

    //看看有几个数据
    size_t getCount()const{
        // if (head>=tail)
        // {
        //     return head-tail; 
        // }else{
        //     return SIZE-(tail-head);
        // }
        return (head-tail+SIZE)%SIZE;
    }

    //覆盖模式（覆盖掉旧数据）
    void push_overwrite(T item){
        size_t next=(head+1)%SIZE;
        if (next==tail)
        {
            tail=(tail+1)%SIZE;
        }
        buffer[next]=item;
        head=next;
    }

};

// 全局变量，方便两个线程访问
RingBuffer<char, 50> uartBuffer; 
std::atomic<bool> isFinished(false); // 标志位：数据发完了吗？

void ISR_Simulation() {
    const char* rawData = "GPS_DATA:LAT=31.23,LON=121.47;DATA_END";
    for (int i = 0; rawData[i] != '\0'; ++i) {
        if (!uartBuffer.push(rawData[i])) {
            std::cout << "\n[溢出]";
        }
        // 模拟中断触发频率：每10毫秒进来一个字节
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    isFinished = true; // 发完了
}

void MainLoop_Simulation() {
    while (!isFinished || uartBuffer.getCount() > 0) {
        char data;
        if (uartBuffer.pop(data)) {
            std::cout << data << std::flush;
        }
        // 模拟处理很慢：每50毫秒处理一个字节
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
    std::cout << "\n[处理完毕]" << std::endl;
}

int main(){
    // 开启两个线程同时跑
    std::thread producer(ISR_Simulation);
    std::thread consumer(MainLoop_Simulation);

    // 等待两个线程结束
    producer.join();
    consumer.join();
    return 0;
}
