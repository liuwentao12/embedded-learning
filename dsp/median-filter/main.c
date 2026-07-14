#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WINDOW_SIZE 5
#define SAMPLE_COUNT 200

typedef struct 
{
    float buffer[WINDOW_SIZE];
    int index;
    int count;
} MedianFilter;

void Median_Init(MedianFilter *fliter)
{
    memset(fliter->buffer,0,sizeof(fliter->buffer));
    fliter->index=0;
    fliter->count=0;
}

static void sort_float_array(float *arr,int len)
{
    for (int i = 0; i < len-1; i++)
    {
        for (int j = 0; j < len-1-i; j++)
        {
            if (arr[j]>arr[j+1])
            {
                float temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

float Median_Process(MedianFilter *fliter,float new_sample)
{
    fliter->buffer[fliter->index] = new_sample;

    fliter->index = (fliter->index + 1) % WINDOW_SIZE;

    if (fliter->count < WINDOW_SIZE)
    {
        fliter->count++;
    }

    float temp[WINDOW_SIZE];

    for (int i = 0; i < WINDOW_SIZE; i++)
    {
        temp[i]=fliter->buffer[i];
    }

    sort_float_array(temp,fliter->count);

    return temp[fliter->count / 2];
    
}

int main(void)
{
    MedianFilter filter;
    Median_Init(&filter);

    srand((unsigned int)time(NULL));

    FILE *fp = fopen("median_data.csv","w");
    if (fp == NULL)
    {
        printf("Fail to creat CSV file.\n");
        return -1;
    }

    fprintf(fp,"Time,Perfect,Noisy,Median\n");

    for (int i = 0; i < SAMPLE_COUNT; i++)
    {
        float t = i * 0.1f;

        // 1. 理想信号：正弦波
        float perfect_signal = sinf(t) * 10.0f;

        // 2. 普通随机噪声：小幅抖动，范围约 -1.0 ~ +1.0
        float random_noise = ((rand() % 200) / 100.0f - 1.0f);

        // 3. 尖峰噪声：每隔 35 个点制造一次异常值
        float spike_noise = 0.0f;
        if (i % 35 == 10) {
            spike_noise = 18.0f;
        } else if (i % 35 == 25) {
            spike_noise = -18.0f;
        }

        float noisy_signal = perfect_signal + random_noise + spike_noise;
        float median_signal = Median_Process(&filter, noisy_signal);
        
        fprintf(fp,"%d,%f,%f,%f\n",i,perfect_signal,noisy_signal,median_signal);
    }
    fclose(fp);
    
    printf("median_data.csv generated successfully.\n");

    return 0;
}