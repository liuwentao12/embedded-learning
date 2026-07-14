# Embedded Learning

个人嵌入式学习记录，主要保存能够独立运行或复现的小实验。

内容包括 C/C++ 基础、FreeRTOS、Linux、Zephyr 设备模型、设备树、DSP 和简单 TinyML 实验。这里不尝试重新实现 Zephyr、FreeRTOS 或 Linux，也不作为正式项目发布。

部分代码只是某个学习阶段的实验，可能不完整或保留已知问题，具体状态写在对应目录的 README 中。

## 目录

- `c/`：指针、函数指针和可变参数等 C 语言基础。
- `cpp/`：C++ 基础、算法和数据结构练习。
- `freertos/`：基于 FreeRTOS POSIX port 的任务调度实验。
- `linux/`：Shell、交叉编译和设备树练习。
- `zephyr/`：用普通 C 模拟 Zephyr 设备模型的实验。
- `dsp/`：FFT、低通、中值和移动平均滤波。
- `tinyml/`：小型模型训练和转换实验。
- `unsorted/`：尚未整理完成或无法确认最终归类的阶段性代码。

每个实验的依赖和最简单运行方式见其目录内的 README。
