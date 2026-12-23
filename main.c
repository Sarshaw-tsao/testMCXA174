/*
 * FRDM-MCXA174 LED bring-up example (bare metal, no SDK).
 *
 * Purpose: smallest possible image to verify basic boot + LED pins
 * after the AM32 bootloader did not run / LED did not light.
 *   LED0 = P3_18, LED1 = P3_19, LED3 = P3_21 (per KKo 2026-12-23)
 *   Low active assumed (drive low = on); polarity NOT yet confirmed
 *   on hardware. If LEDs stay dark but pins measure ~0 V, polarity
 *   is inverted: set LED_ACTIVE_LOW to 0 and rebuild.
 *
 * Clock: untouched reset default (FIRC, no PLL). Deliberately no
 * clock init so a clock-config fault cannot masquerade as dead code.
 *
 * Register addresses/bits taken from the MCXA174 SDK headers in the
 * am32-bootloader-frdm-mcxa174 tree (MCXA174_COMMON.h, PERI_MRCC /
 * PERI_PORT / PERI_GPIO) and cross-checked against blutil.h
 * bl_gpio_init(), which uses the same sequence for P3_18.
 */
#include <stdint.h>

#define LED_ACTIVE_LOW 1   /* 1: drive low = on; 0: drive high = on */
#define LED_BLINK      0   /* 1: toggle all LEDs slowly (proves running) */

/* MRCC0 / SYSCON share base 0x40091000 */
#define MRCC_GLB_RST1_SET (*(volatile uint32_t *)0x40091014u)
#define MRCC_GLB_RST2_SET (*(volatile uint32_t *)0x40091024u)
#define MRCC_GLB_CC1_SET  (*(volatile uint32_t *)0x40091054u)
#define MRCC_GLB_CC2_SET  (*(volatile uint32_t *)0x40091064u)
#define SYSCON_CLKUNLOCK  (*(volatile uint32_t *)0x400913FCu) /* base+0x3FC */

#define PORT3_PCR(n) (*(volatile uint32_t *)(0x400BF000u + 0x80u + 4u * (n)))
#define GPIO3_PDOR   (*(volatile uint32_t *)(0x40105000u + 0x40u))
#define GPIO3_PSOR   (*(volatile uint32_t *)(0x40105000u + 0x44u))
#define GPIO3_PCOR   (*(volatile uint32_t *)(0x40105000u + 0x48u))
#define GPIO3_PDDR   (*(volatile uint32_t *)(0x40105000u + 0x54u))

#define LED_MASK ((1u << 18) | (1u << 19) | (1u << 21)) /* P3_18/19/21 */

static void led_pin_init(uint32_t pin)
{
    /* PCR: MUX(0)=GPIO (bits 11:8), IBE=0 (bit12), PE=0 (bit1), PS=0 (bit0) */
    uint32_t pcr = PORT3_PCR(pin);
    pcr &= ~((0xFu << 8) | (1u << 12) | (1u << 1) | (1u << 0));
    PORT3_PCR(pin) = pcr;
}

int main(void)
{
    /* Unlock clock config, enable PORT3/GPIO3 clocks, release reset.
     * PORT3 = GLB_CC1/GLB_RST1 bit 15; GPIO3 = GLB_CC2/GLB_RST2 bit 7. */
    SYSCON_CLKUNLOCK = 0u;                 /* UNLOCK bit0 = 0: unlocked */
    MRCC_GLB_CC1_SET  = (1u << 15);        /* PORT3 clock */
    MRCC_GLB_CC2_SET  = (1u << 7);         /* GPIO3 clock */
    MRCC_GLB_RST1_SET = (1u << 15);        /* PORT3 out of reset */
    MRCC_GLB_RST2_SET = (1u << 7);         /* GPIO3 out of reset */
    SYSCON_CLKUNLOCK = 1u;                 /* freeze again */

    led_pin_init(18);                      /* LED0 P3_18 */
    led_pin_init(19);                      /* LED1 P3_19 */
    led_pin_init(21);                      /* LED3 P3_21 */

    /* Set output level before enabling direction: no glitch. */
#if LED_ACTIVE_LOW
    GPIO3_PCOR = LED_MASK;                 /* low = on */
#else
    GPIO3_PSOR = LED_MASK;                 /* high = on */
#endif
    GPIO3_PDDR |= LED_MASK;                /* outputs */

    for (;;) {
#if LED_BLINK
        /* Crude delay at reset-default clock; period is approximate. */
        for (volatile uint32_t i = 0; i < 2000000u; i++) { }
        GPIO3_PDOR ^= LED_MASK;
#endif
    }
}
