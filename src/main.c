
#include "kernel/console.h"
#include "kernel/process.h"
#include "kernel/memory.h"

#define COMMAND_SIZE 64

static int string_compare(const char *a, const char *b)
{
    while (*a && *b) {
        if (*a != *b)
            return 0;

        a++;
        b++;
    }

    return (*a == '\0' && *b == '\0');
}

static void read_command(char *buffer)
{
    int index = 0;

    while (1) {
        char c = console_getc();

        if (c == '\r' || c == '\n') {
            console_puts("\n");
            break;
        }

        if (c == '\b' || c == 127) {
            if (index > 0) {
                index--;
                console_puts("\b \b");
            }
            continue;
        }

        if (c >= 32 && c <= 126 &&
            index < COMMAND_SIZE - 1) {
            buffer[index++] = c;
            console_putc(c);
        }
    }

    buffer[index] = '\0';
}

static void show_help(void)
{
    console_puts("\n--- AVAILABLE COMMANDS ---\n");
    console_puts("help     - Show all commands\n");
    console_puts("process  - Display process table\n");
    console_puts("memory   - Display memory status\n");
    console_puts("clear    - Clear terminal screen\n");
    console_puts("--------------------------\n");
}

static void execute_command(char *command)
{
    if (string_compare(command, "help")) {
        show_help();
    }
    else if (string_compare(command, "process")) {
        process_list();
    }
    else if (string_compare(command, "memory")) {
        memory_print_status();
    }
    else if (string_compare(command, "clear")) {
        console_puts("\033[2J\033[H");
    }
    else if (command[0] == '\0') {
        return;
    }
    else {
        console_puts("Unknown command! Type help.\n");
    }
}

void kernel_main(void)
{
    process_init();
    memory_init();

    console_puts("\n");
    console_puts("================================\n");
    console_puts("       RISC-V PROJECT OS        \n");
    console_puts("================================\n");

    console_puts("Kernel booted successfully!\n");

    process_create("System", 64);
    process_create("Browser", 128);
    process_create("Editor", 96);

    memory_alloc(1024);
    memory_alloc(2048);

    console_puts("\nInteractive Command Shell Ready!\n");
    show_help();

    while (1) {
        char command[COMMAND_SIZE];

        console_puts("\nOS> ");
        read_command(command);
        execute_command(command);
    }
}
