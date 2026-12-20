#include <stdint.h>

extern uint32_t _sidata;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;
extern uint32_t _estack;

void Reset_Handler(void);

__attribute__((section(".isr_vector")))
const uint32_t vector_table[] = {
    (uint32_t)&_estack,         // 0x00: początkowy SP
    (uint32_t)&Reset_Handler,   // 0x04: adres startu
};

int main(void);

void Reset_Handler(void)
{
	uint32_t *init_values_ptr = &_sidata;
	uint32_t *data_ptr = &_sdata;
		if (init_values_ptr != data_ptr)
		{
			while (data_ptr < &_edata)
				*data_ptr++ = *init_values_ptr++;
		}
	for (uint32_t *bss_ptr = &_sbss; bss_ptr < &_ebss;)
	{
		*bss_ptr++ = 0;
	}
	main();
	while(1);
}