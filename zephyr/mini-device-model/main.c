#include <stdio.h>
#include <stdbool.h>

struct device
{
    const char *name;
    const char *config;
    void *data;
    const void *api;

    int (*init)(const struct device *dev);
    bool ready;
};

/* LED 固定配置 */
struct led_config
{
    int pin;
    bool active_high;
};
/* LED 运行时状态 */

struct led_data
{
    bool is_on;
};

/* LED 对外提供的操作 */
struct led_api
{
    int (*on)(const struct device *dev);
    int (*off)(const struct device *dev);
};

/* LED 驱动内部实现 */
static int led_driver_on(const struct device *dev)
{
    struct led_data *data = dev->data;
    const struct led_config *config = dev->config;

    data->is_on = true;
    printf("%s: pin %d LED ON\n", dev->name, config->pin);

    return 0;
}

static int led_drive_off(const struct device *dev)
{
    struct led_data *data = dev->data;
    const struct led_config *config = dev->config;

    data->is_on = false;
    printf("%s: pin %d LED OFF\n", dev->name, config->pin);

    return 0;
}

static int led_driver_init(const struct device *dev)
{
    struct led_data *data = dev->data;
    data->is_on = false;
    printf("%s initialized\n",dev->name);

    return 0;
}

/*led驱动函数表*/
static const struct led_api led_api_impl = {
    .on = led_driver_on,
    .off = led_drive_off,
};

/*LED 配置和状态*/
static const struct led_config status_led_config  = {
    .pin = 5,
    .active_high = true,
};

static struct led_data status_led_data;

/* 模拟 Zephyr 的设备注册宏 */
#define DEVICE_DEFINE(dev_id, init_fn, data_ptr, config_ptr, api_ptr) \
    struct device dev_id = {                                         \
        .name = #dev_id,                                             \
        .config = config_ptr,                                        \
        .data = data_ptr,                                            \
        .api = api_ptr,                                              \
        .init = init_fn,                                             \
        .ready = false,                                              \
    }

#define DEVICE_DT_GET(node_id) (&node_id)

/*创建一个设备对象*/
DEVICE_DEFINE(status_led, led_driver_init, &status_led_data, &status_led_config, &led_api_impl);

/*通用设备初始化*/
static int device_init(struct device *dev)
{
    int ret = dev->init(dev);

    dev->ready = (ret == 0);
    return ret;
}

static bool device_is_ready(const struct device *dev)
{
    return dev != NULL && dev->ready;
}

/* LED 公共接口 */
static int led_on(const struct device *dev)
{
    if(!device_is_ready(dev)) return -1;

    const struct led_api *api = dev->api;
    return api->on(dev);
}

static int led_off(const struct device *dev)
{
    if (!device_is_ready(dev)) return -1;

    const struct led_api *api = dev->api;
    return api->off(dev);
}

int main(void)
{
    struct device *led = DEVICE_DT_GET(status_led);

    device_init(led);

    if(!device_is_ready(led))
    {
        printf("device not ready\n");
        return -1;
    }
    led_on(led);
    led_off(led);
}
