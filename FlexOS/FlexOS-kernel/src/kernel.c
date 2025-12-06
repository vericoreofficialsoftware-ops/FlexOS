/* src/kernel.c */
#include <stdint.h>

static inline void outb(uint16_t port, uint8_t val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

void kmain() {
    volatile uint16_t *video = (uint16_t *)0xB8000;
    const char *msg = "NovaLinux kernel (minimal) booted - press any key to reboot";
    for (int i = 0; msg[i]; ++i) {
        video[i] = (uint16_t)msg[i] | (uint16_t)0x0F00;
    }

    /* simple keyboard wait: read from port 0x60 */
    uint8_t sc;
    while (1) {
        unsigned char status;
        __asm__ volatile ("inb %1, %0" : "=a"(status) : "Nd"(0x64));
        if (status & 1) {
            __asm__ volatile ("inb %1, %0" : "=a"(sc) : "Nd"(0x60));
            /* any key pressed -> reboot via keyboard controller */
            outb(0x64, 0xFE);
        }
    }
}
