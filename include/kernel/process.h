
#ifndef PROCESS_H
#define PROCESS_H

#define MAX_PROCESSES 10
#define PROCESS_NAME_LENGTH 20

typedef enum {
    PROCESS_NEW,
    PROCESS_READY,
    PROCESS_RUNNING,
    PROCESS_WAITING,
    PROCESS_TERMINATED
} ProcessState;

typedef struct {
    unsigned int pid;
    char name[PROCESS_NAME_LENGTH];
    ProcessState state;
    unsigned int memory_used;
    int active;
} Process;

void process_init(void);
int process_create(const char *name, unsigned int memory);
int process_terminate(unsigned int pid);
int process_start(unsigned int pid);
int process_wait(unsigned int pid);
int process_resume(unsigned int pid);
void process_list(void);
void process_monitor(void);

#endif
