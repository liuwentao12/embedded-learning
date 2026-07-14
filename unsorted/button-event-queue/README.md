# Button event queue

用普通 C 模拟按键事件队列和状态处理。目录来源带有 FreeRTOS 名称，但代码没有使用 FreeRTOS API，因此暂时放在 `unsorted`。

```sh
mkdir -p build
gcc -std=c11 -Wall -Wextra main.c -o build/button-event-queue
./build/button-event-queue
```
