# STM32MP157 hello

最小 Linux 用户态程序，用于比较本机编译和 ARM 交叉编译结果。

本机验证：

```sh
mkdir -p build
gcc -std=c11 -Wall -Wextra main.c -o build/hello-host
./build/hello-host
```

交叉编译器名称取决于本机工具链，例如：

```sh
arm-linux-gnueabihf-gcc main.c -o build/hello-arm
```
