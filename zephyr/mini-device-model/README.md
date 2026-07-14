# Mini device model

用普通 C 模拟 Zephyr 设备模型中的配置、运行时数据、API 表、初始化和设备获取流程。

这不是 Zephyr 应用，也没有使用 Zephyr 头文件。当前 `config` 字段类型与实际配置结构体不匹配，编译器会给出警告，暂时保留为阶段性实验。

```sh
mkdir -p build
gcc -std=c11 -Wall -Wextra main.c -o build/mini-device-model
./build/mini-device-model
```
