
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

static int string_starts_with(const char *text, const char *prefix)
{
    while (*prefix) {
        if (*text != *prefix)
            return 0;
        text++;
        prefix++;
    }

    return 1;
}

static unsigned int parse_number(const char *text, int *valid)
{
    unsigned int number = 0;

    *valid = 0;

    if (*text == '\0')
        return 0;

    while (*text) {
        if (*text < '0' || *text > '9')
            return 0;

        number = number * 10 + (*text - '0');
        text++;
    }

    *valid = 1;
    return number;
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
    console_puts("help          - Show all commands\n");
    console_puts("process       - Display process table\n");
    console_puts("monitor       - Show process monitoring\n");
    console_puts("create <name> - Create a process\n");
    console_puts("kill <pid>    - Terminate a process\n");
    console_puts("start <pid>   - Start a Ready process\n");
    console_puts("wait <pid>    - Move Running process to Waiting\n");
    console_puts("resume <pid>  - Resume a Waiting process\n");
    console_puts("memory        - Display memory status\n");
    console_puts("clear         - Clear terminal screen\n");
    console_puts("--------------------------\n");
}

static void execute_command(char *command)
{
    int valid;
    unsigned int pid;

    if (string_compare(command, "help")) {
        show_help();
    }
    else if (string_compare(command, "process")) {
        process_list();
    }
    else if (string_compare(command, "monitor")) {
        process_monitor();
    }
    else if (string_starts_with(command, "create ")) {
        char *name = command + 7;

        if (*name == '\0') {
            console_puts("Usage: create <name>\n");
            return;
        }

        process_create(name, 64);
    }
    else if (string_starts_with(command, "kill ")) {
        pid = parse_number(command + 5, &valid);

        if (!valid || pid == 0) {
            console_puts("Usage: kill <pid>\n");
            return;
        }

        process_terminate(pid);
    }
    else if (string_starts_with(command, "start ")) {
        pid = parse_number(command + 6, &valid);

        if (!valid || pid == 0) {
            console_puts("Usage: start <pid>\n");
            return;
        }

        process_start(pid);
    }
    else if (string_starts_with(command, "wait ")) {
        pid = parse_number(command + 5, &valid);

        if (!valid || pid == 0) {
            console_puts("Usage: wait <pid>\n");
            return;
        }

        process_wait(pid);
    }
    else if (string_starts_with(command, "resume ")) {
        pid = parse_number(command + 7, &valid);

        if (!valid || pid == 0) {
            console_puts("Usage: resume <pid>\n");
            return;
        }

        process_resume(pid);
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
