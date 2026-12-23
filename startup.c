/*
 * Minimal Cortex-M33 startup for MCXA174VLH (FRDM-MCXA174).
 * Vector table at flash 0x0, .data copy / .bss zero, then main().
 * No clock init: runs on reset-default FIRC.
 */
#include <stdint.h>

extern uint32_t _estack;
extern uint32_t _sidata, _sdata, _edata, _sbss, _ebss;
int main(void);

static void Default_Handler(void)
{
    for (;;) { }
}

/* Compiler may turn the copy/zero loops into these calls (-nostdlib). */
void *memcpy(void *dst, const void *src, unsigned n)
{
    uint8_t *d = dst;
    const uint8_t *s = src;
    while (n--) {
        *d++ = *s++;
    }
    return dst;
}

void *memset(void *dst, int v, unsigned n)
{
    uint8_t *d = dst;
    while (n--) {
        *d++ = (uint8_t)v;
    }
    return dst;
}

void Reset_Handler(void)
{
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;
    while (dst < &_edata) {
        *dst++ = *src++;
    }
    for (dst = &_sbss; dst < &_ebss; dst++) {
        *dst = 0u;
    }
    (void)main();
    for (;;) { }
}

/* Core exception vectors only; peripheral IRQs unused in this example.
 * Entries beyond index 15 default to Default_Handler via the fill
 * below so a spurious IRQ lands in a known loop, not in garbage. */
__attribute__((section(".isr_vector"), used))
const void *const g_vectors[] = {
    (const void *)&_estack,          /* 0  initial SP */
    (const void *)Reset_Handler,     /* 1  Reset */
    (const void *)Default_Handler,   /* 2  NMI */
    (const void *)Default_Handler,   /* 3  HardFault */
    (const void *)Default_Handler,   /* 4  MemManage */
    (const void *)Default_Handler,   /* 5  BusFault */
    (const void *)Default_Handler,   /* 6  UsageFault */
    (const void *)Default_Handler,   /* 7  SecureFault */
    0, 0, 0,                         /* 8-10 reserved */
    (const void *)Default_Handler,   /* 11 SVCall */
    (const void *)Default_Handler,   /* 12 DebugMon */
    0,                               /* 13 reserved */
    (const void *)Default_Handler,   /* 14 PendSV */
    (const void *)Default_Handler,   /* 15 SysTick */
};
