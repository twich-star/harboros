#include <kernel/console.h>

#define VGA_WIDTH  80
#define VGA_HEIGHT 25
#define VGA_MEMORY ((uint16_t *)0xB8000)

enum vga_color {
    VGA_COLOR_BLACK = 0,
    VGA_COLOR_BLUE = 1,
    VGA_COLOR_GREEN = 2,
    VGA_COLOR_CYAN = 3,
    VGA_COLOR_RED = 4,
    VGA_COLOR_MAGENTA = 5,
    VGA_COLOR_BROWN = 6,
    VGA_COLOR_LIGHT_GREY = 7,
    VGA_COLOR_DARK_GREY = 8,
    VGA_COLOR_LIGHT_BLUE = 9,
    VGA_COLOR_LIGHT_GREEN = 10,
    VGA_COLOR_LIGHT_CYAN = 11,
    VGA_COLOR_LIGHT_RED = 12,
    VGA_COLOR_LIGHT_MAGENTA = 13,
    VGA_COLOR_LIGHT_BROWN = 14,
    VGA_COLOR_WHITE = 15
};

static size_t console_row;
static size_t console_col;
static uint8_t console_color;
static uint16_t *const vga_buffer = VGA_MEMORY;

static inline uint8_t vga_entry_color(uint8_t fg, uint8_t bg) {
    return (uint8_t)(fg | (bg << 4));
}

static inline uint16_t vga_entry(char c, uint8_t color) {
    return (uint16_t)c | ((uint16_t)color << 8);
}

static void console_put_entry(char c, uint8_t color, size_t x, size_t y) {
    vga_buffer[y * VGA_WIDTH + x] = vga_entry(c, color);
}

static void console_scroll(void) {
    if (console_row < VGA_HEIGHT) {
        return;
    }

    for (size_t y = 1; y < VGA_HEIGHT; y++) {
        for (size_t x = 0; x < VGA_WIDTH; x++) {
            vga_buffer[(y - 1) * VGA_WIDTH + x] = vga_buffer[y * VGA_WIDTH + x];
        }
    }

    for (size_t x = 0; x < VGA_WIDTH; x++) {
        console_put_entry(' ', console_color, x, VGA_HEIGHT - 1);
    }

    console_row = VGA_HEIGHT - 1;
}

void console_clear(void) {
    console_row = 0;
    console_col = 0;
    for (size_t y = 0; y < VGA_HEIGHT; y++) {
        for (size_t x = 0; x < VGA_WIDTH; x++) {
            console_put_entry(' ', console_color, x, y);
        }
    }
}

void console_set_color(uint8_t fg, uint8_t bg) {
    console_color = vga_entry_color(fg, bg);
}

void console_init(void) {
    console_set_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);
    console_clear();
}

void console_putc(char c) {
    if (c == '\n') {
        console_col = 0;
        console_row++;
        console_scroll();
        return;
    }

    console_put_entry(c, console_color, console_col, console_row);
    console_col++;
    if (console_col >= VGA_WIDTH) {
        console_col = 0;
        console_row++;
        console_scroll();
    }
}

void console_write(const char *s) {
    for (size_t i = 0; s[i] != '\0'; i++) {
        console_putc(s[i]);
    }
}
