
#include "kernel/process.h"
#include "kernel/console.h"

static Process process_table[MAX_PROCESSES];
static unsigned int next_pid = 1;

static const char *state_name(ProcessState state)
{
    switch (state) {
        case PROCESS_NEW: return "New";
        case PROCESS_READY: return "Ready";
        case PROCESS_RUNNING: return "Running";
        case PROCESS_WAITING: return "Waiting";
        case PROCESS_TERMINATED: return "Terminated";
        default: return "Unknown";
    }
}

void process_init(void)
{
    for (int i = 0; i < MAX_PROCESSES; i++) {
        process_table[i].active = 0;
    }

    next_pid = 1;
}

int process_create(const char *name, unsigned int memory)
{
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (!process_table[i].active) {
            Process *p = &process_table[i];

            p->pid = next_pid++;
            int j = 0;

            while (name[j] && j < PROCESS_NAME_LENGTH - 1) {
                p->name[j] = name[j];
                j++;
            }

            p->name[j] = '\0';
            p->state = PROCESS_READY;
            p->memory_used = memory;
            p->active = 1;

            console_puts("Process created. PID: ");
            console_putint(p->pid);
            console_puts("\n");

            return (int)p->pid;
        }
    }

    console_puts("Error: Process table is full!\n");
    return -1;
}

int process_terminate(unsigned int pid)
{
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (process_table[i].active &&
            process_table[i].pid == pid) {

            process_table[i].state = PROCESS_TERMINATED;
            process_table[i].active = 0;

            console_puts("Process terminated. PID: ");
            console_putint(pid);
            console_puts("\n");

            return 1;
        }
    }

    console_puts("Error: Process not found!\n");
    return 0;
}

int process_start(unsigned int pid)
{
    for (int i = 0; i < MAX_PROCESSES; i++) {
        Process *p = &process_table[i];

        if (p->active && p->pid == pid) {
            if (p->state != PROCESS_READY) {
                console_puts("Error: Process is not Ready!\n");
                return 0;
            }

            p->state = PROCESS_RUNNING;
            console_puts("Process is now Running. PID: ");
            console_putint(pid);
            console_puts("\n");
            return 1;
        }
    }

    console_puts("Error: Process not found!\n");
    return 0;
}

int process_wait(unsigned int pid)
{
    for (int i = 0; i < MAX_PROCESSES; i++) {
        Process *p = &process_table[i];

        if (p->active && p->pid == pid) {
            if (p->state != PROCESS_RUNNING) {
                console_puts("Error: Only Running process can Wait!\n");
                return 0;
            }

            p->state = PROCESS_WAITING;
            console_puts("Process is now Waiting. PID: ");
            console_putint(pid);
            console_puts("\n");
            return 1;
        }
    }

    console_puts("Error: Process not found!\n");
    return 0;
}

int process_resume(unsigned int pid)
{
    for (int i = 0; i < MAX_PROCESSES; i++) {
        Process *p = &process_table[i];

        if (p->active && p->pid == pid) {
            if (p->state != PROCESS_WAITING) {
                console_puts("Error: Process is not Waiting!\n");
                return 0;
            }

            p->state = PROCESS_READY;
            console_puts("Process resumed. PID: ");
            console_putint(pid);
            console_puts("\n");
            return 1;
        }
    }

    console_puts("Error: Process not found!\n");
    return 0;
}

void process_list(void)
{
    console_puts("\n--- PROCESS TABLE ---\n");

    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (process_table[i].active) {
            Process *p = &process_table[i];

            console_puts("PID: ");
            console_putint(p->pid);

            console_puts(" | Name: ");
            console_puts(p->name);

            console_puts(" | State: ");
            console_puts(state_name(p->state));

            console_puts(" | Memory: ");
            console_putint(p->memory_used);
            console_puts(" KB\n");
        }
    }

    console_puts("---------------------\n");
}

void process_monitor(void)
{
    unsigned int total = 0;
    unsigned int new_count = 0;
    unsigned int ready = 0;
    unsigned int running = 0;
    unsigned int waiting = 0;

    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (process_table[i].active) {
            total++;

            switch (process_table[i].state) {
                case PROCESS_NEW:
                    new_count++;
                    break;
                case PROCESS_READY:
                    ready++;
                    break;
                case PROCESS_RUNNING:
                    running++;
                    break;
                case PROCESS_WAITING:
                    waiting++;
                    break;
                default:
                    break;
            }
        }
    }

    console_puts("\n===== PROCESS MONITOR =====\n");

    console_puts("Total Processes: ");
    console_putint(total);
    console_puts("\n");

    console_puts("New Processes: ");
    console_putint(new_count);
    console_puts("\n");

    console_puts("Ready Processes: ");
    console_putint(ready);
    console_puts("\n");

    console_puts("Running Processes: ");
    console_putint(running);
    console_puts("\n");

    console_puts("Waiting Processes: ");
    console_putint(waiting);
    console_puts("\n");

    console_puts("Available Slots: ");
    console_putint(MAX_PROCESSES - total);
    console_puts("\n");

    console_puts("===========================\n");
}
