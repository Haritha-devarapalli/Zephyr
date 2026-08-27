/* this code will use multi threads */
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>

#define LED0_NODE DT_ALIAS(led0)
#define LED1_NODE DT_ALIAS(led1)

static const struct gpio_dt_spec led0 =
    GPIO_DT_SPEC_GET(LED0_NODE, gpios);

static const struct gpio_dt_spec led1 =
    GPIO_DT_SPEC_GET(LED1_NODE, gpios);


                
void led0_thread(void)
{
    while (1) {
        gpio_pin_toggle_dt(&led0);
        k_msleep(5000);
    }
}
void led1_thread(void)
{
    while (1) {
        gpio_pin_toggle_dt(&led1);
        k_msleep(1000);
    }
}

K_THREAD_DEFINE(led0_tid, 1024, led0_thread,
                NULL, NULL, NULL, 5, 0, 0);

K_THREAD_DEFINE(led1_tid, 1024, led1_thread,
                NULL, NULL, NULL, 5, 0, 0);
int main(void)
{
    gpio_pin_configure_dt(&led0, GPIO_OUTPUT_INACTIVE);

    gpio_pin_configure_dt(&led1, GPIO_OUTPUT_INACTIVE);


    return 0;
}



/*this code is enable 2 leds by using gpio and zephyr
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>

#define LED0_NODE DT_ALIAS(led0)
#define LED1_NODE DT_ALIAS(led1)

static const struct gpio_dt_spec led0 =
    GPIO_DT_SPEC_GET(LED0_NODE, gpios);

static const struct gpio_dt_spec led1 =
    GPIO_DT_SPEC_GET(LED1_NODE, gpios);

int main(void)
{
    int ret;

    ret = gpio_pin_configure_dt(&led0, GPIO_OUTPUT_INACTIVE);
    if (ret < 0) {
        return 0;
    }

    ret = gpio_pin_configure_dt(&led1, GPIO_OUTPUT_INACTIVE);
    if (ret < 0) {
        return 0;
    }

    while (1) {
        gpio_pin_toggle_dt(&led0);
        k_msleep(1000);

        gpio_pin_toggle_dt(&led1);
        k_msleep(500);
    }

    return 0;
}*/





/*this code is for controlling an LED using Zephyr's GPIO API 
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>

#define LED_NODE DT_ALIAS(led6)

static const struct gpio_dt_spec led6 =
    GPIO_DT_SPEC_GET(LED_NODE, gpios);

int main(void)
{
    int ret;

    ret = gpio_pin_configure_dt(&led6, GPIO_OUTPUT_INACTIVE);

    if (ret < 0) {
        return 0;
    }

    while (1) {
        gpio_pin_toggle_dt(&led6);
        k_msleep(1000);
    }

    return 0;
}*/