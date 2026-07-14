# Step response

比较多个 alpha 值对阶跃输入的响应速度。

```sh
mkdir -p build
gcc -std=c11 -Wall -Wextra main.c -o build/step-response
./build/step-response
python3 plot.py
```

绘图需要 `pandas` 和 `matplotlib`。
