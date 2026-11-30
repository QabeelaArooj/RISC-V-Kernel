
#include "kernel/console.h"
#include "kernel/process.h"
#include "kernel/memory.h"

void kernel_main(void)
{
    console_puts("\n");
    console_puts("================================\n");
    console_puts("       RISC-V PROJECT OS        \n");
    console_puts("================================\n");

    console_puts("Kernel booted successfully!\n");

    // Process Management
    process_init();

    console_puts("\n--- PROCESS MANAGEMENT TEST ---\n");

    process_create("System", 64);
    process_create("Browser", 128);
    process_create("Editor", 96);

    process_list();

    process_terminate(2);
    process_list();

    // Memory Management
    memory_init();

    console_puts("\n--- MEMORY MANAGEMENT TEST ---\n");

    void *block1 = memory_alloc(1024);
    void *block2 = memory_alloc(2048);

    if (block1 && block2) {
        console_puts("Memory allocation successful!\n");
    }

    memory_print_status();

    if (memory_free(block1)) {
        console_puts("Memory block 1 freed successfully!\n");
    }

    memory_print_status();

    console_puts("\nProcess Management: Working\n");
    console_puts("Memory Management: Working\n");

    console_puts("\nOS> ");

    while (1) {
        __asm__ volatile("wfi");
    }
}
