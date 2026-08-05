#include <stdio.h>
#include <stdint.h>
#include<stddef.h>


#define GPIOA_BASE      0x48000000UL
#define GPIOA           ((GPIO_Registers_t *)GPIOA_BASE)

typedef struct
{
    volatile uint32_t MODER;
    volatile uint32_t OTYPER;
    volatile uint32_t OSPEEDR;
    volatile uint32_t PUPDR;
    volatile uint32_t IDR;
    volatile uint32_t ODR;
    volatile uint32_t BSRR;
    volatile uint32_t LCKR;
    volatile uint32_t AFRL;
    volatile uint32_t AFRH;
} GPIO_Registers_t;

void init()
{   //一个IO由两字节控制
    GPIOA->MODER &= ~(3UL << (5U * 2U));
    GPIOA->MODER |= (1UL << (5U * 2U)); 
    GPIOA->BSRR = (1UL << 5U);
/*清除 GPIOA 第5号引脚的两个模式位将模式写为 01，也就是输出模式,向 BSRR 的第5位写1，让 PA5 输出高电平*/
}

typedef struct
{
    volatile uint32_t CTRL;
    volatile uint32_t STATUS;
    volatile uint32_t DATA;
}DeviceRegs_t;

typedef struct
{
    float target_temp;
    float heating_power;
} HeatingParam_t;

typedef struct
{
    float target_speed;
    float acceleration;
    float deceleration;
} MotorParam_t;

typedef struct
{
    uint16_t frequency;
    uint16_t duty;
} SignalParam_t;

typedef struct
{
    uint8_t mode;

    union
    {
        HeatingParam_t heating;
        MotorParam_t motor;
        SignalParam_t signal;
    } param;
} DeviceCommand_t;

typedef struct
{
    uint8_t channel;
    float gain;
    float offset;
} AdcCalibration_t;

static const AdcCalibration_t g_adc_calibration_table[] =
    {
        {0U, 1.002f, -0.015f},
        {1U, 0.998f, 0.008f},
        {2U, 1.005f, -0.021f}};

int main()
{
    printf("CTRL   offset = %zu\n", offsetof(DeviceRegs_t, CTRL));
    printf("STATUS offset = %zu\n", offsetof(DeviceRegs_t, STATUS));
    printf("DATA   offset = %zu\n", offsetof(DeviceRegs_t, DATA));
    return 0;
}