# Array and pointer sizes

比较字符数组和字符指针的 `sizeof`、`strlen` 结果。

```sh
mkdir -p build
gcc -std=c11 -Wall -Wextra main.c -o build/array-vs-pointer
./build/array-vs-pointer
```
