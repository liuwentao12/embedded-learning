#include<stdint.h>
#include<string.h>
#include<stdio.h>
#include<math.h>
#include<stdlib.h>

#define WINDOWS_SIZE 5

//定义一个滤波器的结构体
typedef struct 
{
    float buffer[WINDOWS_SIZE];//用来存放历史数据的环形缓冲区
    int index;//当前写入位置的索引
    float sum;//当前窗口的数据总和（优化计算速度）
} MovingAverageFilter;

void MAF_Init(MovingAverageFilter *fliter){
    memset(fliter->buffer,0,sizeof(fliter->buffer));
    fliter->index=0;
    fliter->sum=0.0f;
}

//滤波器处理函数
float MAF_Process(MovingAverageFilter *fliter,float new_sample){
    //从总和中减去最老的数据
    fliter->sum -=fliter->buffer[fliter->index];
    //将新数据存入缓冲区
    fliter->buffer[fliter->index] = new_sample;
    //将新数据加入总和
    fliter->sum +=new_sample;
    //更新索引(环形缓冲区)
    fliter->index = (fliter->index+1) % WINDOWS_SIZE;
    //返回当前的平均值
    return fliter->sum / WINDOWS_SIZE;
}


int main(){
    MovingAverageFilter myFliter;
    MAF_Init(&myFliter);

    //1.打开/创建一个CSV文件准备写入
    FILE *fp = fopen("data.csv","w");
    if (fp==NULL)
    {
        printf("无法创建文件\n");
        return -1;
    }

    // 2. 写入表头 (为了绘图方便，用英文防止乱码)
    fprintf(fp, "Time,Perfect,Noisy,Filtered\n");

    //打印CSV表头
    //printf("时间，完美信号，带噪声的信号，滤波后的信号\n");

    //模拟采集100个点的数据
    for (int i = 0; i < 100; i++)
    {
        //生成完美模拟信号（例如一个正弦波）
        float t= i*0.1f;
        float perfect_signal =sin(t)*10.0f;//放大一点，振幅为10

        //模拟ADC采集时混入的随机白噪音（范围-2.5到2.5）
        float noise=(rand()%100 / 100.0f - 0.5f) * 5.0f;
        float noisy_signal=perfect_signal+noise;

        //将带噪声的信号送入DSP滤波器
        float filtered_signal =MAF_Process(&myFliter,noisy_signal);

        //打印出来，用逗号分隔为标准CSV格式
        //printf("%d, %f, %f, %f\n", i, perfect_signal, noisy_signal, filtered_signal);
        
        // 3. 将数据写入 CSV 文件
        fprintf(fp, "%d,%f,%f,%f\n", i, perfect_signal, noisy_signal, filtered_signal);
    }
    
}