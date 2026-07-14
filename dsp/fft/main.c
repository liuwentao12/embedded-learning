#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 256
#define FS 8000.0
#define PI 3.14159265358979323846

void fft(double complex* x, int n) {
    if (n <= 1) return;
    double complex even[n/2];
    double complex odd[n/2];
    for (int i = 0; i < n/2; i++) {
        even[i] = x[i*2];
        odd[i]  = x[i*2 + 1];
    }
    fft(even, n/2);
    fft(odd, n/2);
    for (int k = 0; k < n/2; k++) {
        double complex t = cexp(-I * 2 * PI * k / n) * odd[k];
        x[k]       = even[k] + t;
        x[k + n/2] = even[k] - t;
    }
}

int main() {
    double complex signal[N];

    // 1. 生成我们的模拟 ADC 信号 (50Hz + 1200Hz)
    for (int i = 0; i < N; i++) {
        double t = i / FS; // 当前时间(秒)
        
        // 信号1：50Hz 的强干扰，振幅为 10
        double sig_50 = 10.0 * sin(2 * PI * 50 * t);
        
        // 信号2：1200Hz 的有用信号，振幅为 5
        double sig_1200 = 5.0 * sin(2 * PI * 1200 * t);
        
        // 我们甚至再加一点点随机白噪声
        double noise = ((rand() % 100) / 100.0 - 0.5) * 2.0;

        // 把实数信号存入复数数组（虚部设为0）
        signal[i] = (sig_50 + sig_1200 + noise) + 0.0 * I; 
    }

    // 2. 调用 FFT 黑盒！信号组经过变换，变成了频谱组
    fft(signal, N);

    // 3. 结果写入 CSV (供 Python 画图)
    FILE *fp = fopen("fft_data.csv", "w");
    fprintf(fp, "Frequency,Magnitude\n");

    // 重点：我们只遍历前半部分（N/2），因为后半部分是无用的镜像
    double resolution = FS / N; // 计算频率分辨率 (8000 / 256 = 31.25 Hz)

    for (int i = 0; i < N / 2; i++) {
        // 计算当前数组下标代表的真实物理频率
        double freq = i * resolution;
        
        // 获取复数的模长（也就是该频率的振幅大小）
        // 为什么要除以 (N/2)？这是数学上的归一化要求，不用深究，记住就行
        double magnitude = cabs(signal[i]) / (N / 2); 
        
        // 针对第 0 个点(直流分量)特殊处理归一化
        if(i == 0) magnitude /= 2.0; 

        fprintf(fp, "%f,%f\n", freq, magnitude);
    }

    fclose(fp);
    printf("FFT 处理完成！已生成 fft_data.csv\n");
    return 0;
}