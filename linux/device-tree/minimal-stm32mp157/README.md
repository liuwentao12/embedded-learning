# Minimal STM32MP157 device tree

最小设备树语法练习，包含板级信息、启动参数和一个 LED 节点。它不是完整板级 DTS。

```sh
mkdir -p build
dtc -I dts -O dtb stm32mp157-minimal.dts -o build/stm32mp157-minimal.dtb
```
