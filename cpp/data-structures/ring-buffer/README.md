# Ring buffer

模板环形缓冲区和生产者/消费者模拟。当前版本保留两个已知问题：覆盖写入位置需要复核，生产者和消费者并发访问索引时没有完整同步。

```sh
mkdir -p build
g++ -std=c++17 -Wall -Wextra -pthread main.cpp -o build/ring-buffer
./build/ring-buffer
```
