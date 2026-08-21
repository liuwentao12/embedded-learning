/*学习STM32F1 GPIO寄存器和libopencm3封装 */

#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>

static void gpio_setup(void)
{
    // rcc_periph_clock_enable：开启GPIOC外设时钟
    // STM32外设默认时钟关闭，不开启时钟GPIO完全不工作
    rcc_periph_clock_enable(RCC_GPIOC);
    // 设置GPIOC引脚13
    // 参数1：端口 GPIOC
    // 参数2：模式 GPIO_MODE_OUTPUT_2_MHZ → 输出模式，最大速度2MHz
    // 参数3：配置 GPIO_CNF_OUTPUT_PUSHPULL → 推挽输出
    // 参数4：引脚掩码 GPIO13 → PC13引脚
    gpio_set_mode(GPIOC, GPIO_MODE_OUTPUT_2_MHZ, GPIO_CNF_OUTPUT_PUSHPULL, GPIO13);
}

volatile int counter = 100;

int main(void)
{
    gpio_setup();

    while (1)
    {
        gpio_toggle(GPIOC, GPIO13);
        for (volatile int i = 0; i < 800000; i++)
        {
            //汇编空指令，做一次空操作，消耗CPU时间
            __asm__("nop");
        }
    }
    return 0;
    
}