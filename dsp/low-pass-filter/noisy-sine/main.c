#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define SAMPLE_COUNT 200

typedef struct
{
    float alpha;
    float output;
    float initialized;
} LowPassFilter;

void LPF_Init(LowPassFilter *filter,float alpha)
{
    filter->alpha=alpha;
    filter->output=0.0f;
    filter->initialized=0;
}

float LPF_Process(LowPassFilter *filter,float input)
{
    if (!filter->initialized)
    {
        filter->output=input;
        filter->initialized=1;
        return filter->output;
    }

    filter->output = filter->alpha * input + (1.0f - filter->alpha) * filter->output;

    return filter->output;
}

int main(void)
{
    LowPassFilter filter_08;
    LowPassFilter filter_05;
    LowPassFilter filter_02;
    LowPassFilter filter_005;

    LPF_Init(&filter_08, 0.8f);
    LPF_Init(&filter_05, 0.5f);
    LPF_Init(&filter_02, 0.2f);
    LPF_Init(&filter_005, 0.05f);

    srand((unsigned int)time(NULL));

    FILE *fp = fopen("lpf_data.csv", "w");
    if (fp == NULL) {
        printf("Failed to create CSV file.\n");
        return -1;
    }

    fprintf(fp, "Time,Perfect,Noisy,Alpha_0_8,Alpha_0_5,Alpha_0_2,Alpha_0_05\n");

    for (int i = 0; i < SAMPLE_COUNT; i++) {
        float t = i * 0.1f;

        float perfect_signal = sinf(t) * 10.0f;

        float noise = ((rand() % 200) / 100.0f - 1.0f) * 2.0f;

        float noisy_signal = perfect_signal + noise;

        float y08 = LPF_Process(&filter_08, noisy_signal);
        float y05 = LPF_Process(&filter_05, noisy_signal);
        float y02 = LPF_Process(&filter_02, noisy_signal);
        float y005 = LPF_Process(&filter_005, noisy_signal);

        fprintf(fp, "%d,%f,%f,%f,%f,%f,%f\n",
        i,
        perfect_signal,
        noisy_signal,
        y08,
        y05,
        y02,
        y005);
    }

    fclose(fp);

    printf("lpf_data.csv generated successfully.\n");

    return 0;
}