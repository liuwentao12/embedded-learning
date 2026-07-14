#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"

static volatile uint64_t count_a = 0;
static volatile uint64_t count_b = 0;

static void TaskA(void *arg)
{
    while (1) {
        count_a++;
    }
}

static void TaskB(void *arg)
{
    while (1) {
        count_b++;
    }
}

static void MonitorTask(void *arg)
{
    while (1) {
        vTaskDelay(pdMS_TO_TICKS(1000));

        printf("A: %llu, B: %llu\n",
               (unsigned long long)count_a,
               (unsigned long long)count_b);
    }
}

int main(void)
{
    xTaskCreate(TaskA, "A", 1024, NULL, 1, NULL);
    xTaskCreate(TaskB, "B", 1024, NULL, 1, NULL);
    xTaskCreate(MonitorTask, "Monitor", 1024, NULL, 2, NULL);

    vTaskStartScheduler();

    return 0;
}