
#ifndef MEMORY_H
#define MEMORY_H

#define MEMORY_POOL_SIZE (64 * 1024)
#define MAX_MEMORY_BLOCKS 32

typedef struct {
    unsigned int offset;
    unsigned int size;
    int active;
} MemoryBlock;

void memory_init(void);
void *memory_alloc(unsigned int size);
int memory_free(void *ptr);
unsigned int memory_used(void);
unsigned int memory_available(void);
void memory_print_status(void);

#endif
