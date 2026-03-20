#include <sys/types.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/pwm.h>
#include <zephyr/sys/util.h>
#include <stdint.h>
#include <cmsis_core.h>
#include <zephyr/devicetree.h>

#if !DT_NODE_EXISTS(DT_NODELABEL(flash0))
#error "flash0 node is missing in devicetree"
#endif

#if !DT_NODE_EXISTS(DT_NODELABEL(slot0_partition))
#error "slot0_partition node is missing in devicetree"
#endif

/* The user button alias */
#define BUTTON_NODE DT_ALIAS(sw0)

static const struct gpio_dt_spec button = GPIO_DT_SPEC_GET(BUTTON_NODE, gpios);

struct arm_vector_table {
	uint32_t msp;
	uint32_t reset;
};

static uintptr_t app_start_addr(void)
{
	uintptr_t flash_base = DT_REG_ADDR(DT_NODELABEL(flash0));
	uintptr_t app_off = DT_REG_ADDR(DT_NODELABEL(slot0_partition));

	return flash_base + app_off;
}

static bool app_vector_is_valid(uintptr_t app_addr)
{
	uint32_t sp = *(volatile uint32_t *)app_addr;
	uint32_t sram_start = (uint32_t)CONFIG_SRAM_BASE_ADDRESS;
	uint32_t sram_end = sram_start + (uint32_t)CONFIG_SRAM_SIZE;

	return (sp >= sram_start) && (sp < sram_end);
}

static void jump_to_app(uintptr_t app_addr)
{
	struct arm_vector_table *vt = (struct arm_vector_table *)app_addr;

	irq_lock();

#ifdef CONFIG_CPU_CORTEX_M_HAS_VTOR
	SCB->VTOR = (uint32_t)vt;
#endif

	__set_MSP(vt->msp);
	((void (*)(void))vt->reset)();
}

int main(void)
{
    int ret;
	uintptr_t app_addr = app_start_addr();

	printk("app start address (DT): 0x%08lx\n", (unsigned long)app_addr);

	if (!gpio_is_ready_dt(&button)) {
		return 0;
	}

	ret = gpio_pin_configure_dt(&button, GPIO_INPUT);
	if (ret < 0) {
		return 0;
	}

    int button_state = gpio_pin_get_dt(&button);
    if(button_state != 0){
        while(1){
            printk("Bootloader mode: \n");
            k_sleep(K_SECONDS(1));
        }
    }

    if(app_vector_is_valid(app_addr)){
        printk("vector error, exiting: \n");
        return 0;
    }

    jump_to_app(app_addr);

	return 0;
}

