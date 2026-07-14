# Median filter

对带尖峰噪声的合成正弦信号应用五点中值滤波。

```sh
mkdir -p build
gcc -std=c11 -Wall -Wextra main.c -lm -o build/median-filter
./build/median-filter
python3 plot.py
```

绘图需要 `pandas` 和 `matplotlib`。
