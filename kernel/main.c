#include <kernel/console.h>

/*
 * HarborOS kernel entry point.
 * This is the first C code executed after boot.
 */
void kernel_main(void) {
    console_init();

    console_set_color(11, 0); /* light cyan on black */
    console_write("HarborOS\n");
    console_set_color(7, 0);
    console_write("A small Unix-like hobby operating system.\n\n");

    console_write("Status: kernel booted successfully.\n");
    console_write("Next:   memory management, interrupts, and a basic shell.\n");

    /* Halt loop is handled by boot.S if we return. */
}
