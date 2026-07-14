# Moving average filter

使用环形缓冲区和累计和实现五点移动平均滤波。

```sh
mkdir -p build
gcc -std=c11 -Wall -Wextra main.c -lm -o build/moving-average-filter
./build/moving-average-filter
python3 plot.py
```

绘图需要 `pandas` 和 `matplotlib`。
