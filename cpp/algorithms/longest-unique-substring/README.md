# Longest unique substring

用直接枚举方法计算最长无重复字符子串长度。当前实现主要面向 ASCII 输入；以 `char` 作为数组下标的限制保留为阶段性问题。

```sh
mkdir -p build
g++ -std=c++17 -Wall -Wextra main.cpp -o build/longest-unique-substring
./build/longest-unique-substring
```
