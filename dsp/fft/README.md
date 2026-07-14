# FFT

生成带噪声的合成信号，执行递归 FFT，将频谱写入 CSV，再用 Python 绘图。

```sh
mkdir -p build
gcc -std=c11 -Wall -Wextra main.c -lm -o build/fft-demo
./build/fft-demo
python3 plot.py
```

绘图需要 `pandas` 和 `matplotlib`。
