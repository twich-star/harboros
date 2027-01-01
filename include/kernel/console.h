#ifndef HARBOR_KERNEL_CONSOLE_H
#define HARBOR_KERNEL_CONSOLE_H

#include <kernel/types.h>

void console_init(void);
void console_clear(void);
void console_set_color(uint8_t fg, uint8_t bg);
void console_putc(char c);
void console_write(const char *s);

#endif /* HARBOR_KERNEL_CONSOLE_H */
