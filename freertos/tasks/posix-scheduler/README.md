# POSIX scheduler tasks

使用 FreeRTOS POSIX port 创建两个计数任务和一个监控任务。FreeRTOS 内核是外部依赖，不复制到本仓库。

```sh
make KERNEL_DIR=/absolute/path/to/FreeRTOS-Kernel
./build/freertos-demo
```

程序持续运行，每秒输出一次计数，使用 `Ctrl+C` 结束。已在原始学习环境使用 FreeRTOS-Kernel 提交 `49cec3e` 做过语法检查。

`FreeRTOSConfig.h` 的大小写由 FreeRTOS 固定要求，因此没有改成小写文件名。
