# Noisy sine

比较多个 alpha 值对带噪正弦信号的滤波结果。

```sh
mkdir -p build
gcc -std=c11 -Wall -Wextra main.c -lm -o build/noisy-sine
./build/noisy-sine
python3 plot.py
```

绘图需要 `pandas` 和 `matplotlib`。
