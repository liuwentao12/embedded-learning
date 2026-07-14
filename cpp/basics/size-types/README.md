# Size types

观察 `vector::size()` 的类型、`size_t` 下溢和数组占用字节数。

```sh
mkdir -p build
g++ -std=c++17 -Wall -Wextra main.cpp -o build/size-types
./build/size-types
```
