
#include "kernel/memory.h"
#include "kernel/console.h"

static unsigned char memory_pool[MEMORY_POOL_SIZE]
    __attribute__((aligned(16)));

static MemoryBlock blocks[MAX_MEMORY_BLOCKS];

void memory_init(void)
{
    for (int i = 0; i < MAX_MEMORY_BLOCKS; i++) {
        blocks[i].offset = 0;
        blocks[i].size = 0;
        blocks[i].active = 0;
    }
}

void *memory_alloc(unsigned int size)
{
    if (size == 0 || size > MEMORY_POOL_SIZE)
        return 0;

    unsigned int aligned_size = (size + 15) & ~15U;

    for (int i = 0; i < MAX_MEMORY_BLOCKS; i++) {
        if (!blocks[i].active) {
            unsigned int offset = 0;

            while (offset + aligned_size <= MEMORY_POOL_SIZE) {
                int overlap = 0;
                unsigned int next_offset = offset + 16;

                for (int j = 0; j < MAX_MEMORY_BLOCKS; j++) {
                    if (blocks[j].active) {
                        unsigned int start = blocks[j].offset;
                        unsigned int end = start + blocks[j].size;

                        if (offset < end &&
                            offset + aligned_size > start) {
                            overlap = 1;

                            if (end > next_offset)
                                next_offset = end;
                        }
                    }
                }

                if (!overlap) {
                    blocks[i].offset = offset;
                    blocks[i].size = aligned_size;
                    blocks[i].active = 1;

                    return &memory_pool[offset];
                }

                offset = next_offset;
            }

            return 0;
        }
    }

    return 0;
}

int memory_free(void *ptr)
{
    if (ptr == 0)
        return 0;

    for (int i = 0; i < MAX_MEMORY_BLOCKS; i++) {
        if (blocks[i].active &&
            ptr == &memory_pool[blocks[i].offset]) {

            blocks[i].active = 0;
            blocks[i].size = 0;
            blocks[i].offset = 0;

            return 1;
        }
    }

    return 0;
}

unsigned int memory_used(void)
{
    unsigned int total = 0;

    for (int i = 0; i < MAX_MEMORY_BLOCKS; i++) {
        if (blocks[i].active)
            total += blocks[i].size;
    }

    return total;
}

unsigned int memory_available(void)
{
    return MEMORY_POOL_SIZE - memory_used();
}

void memory_print_status(void)
{
    console_puts("\n--- MEMORY STATUS ---\n");

    console_puts("Total Memory: ");
    console_putint(MEMORY_POOL_SIZE);
    console_puts(" Bytes\n");

    console_puts("Used Memory: ");
    console_putint(memory_used());
    console_puts(" Bytes\n");

    console_puts("Free Memory: ");
    console_putint(memory_available());
    console_puts(" Bytes\n");

    console_puts("---------------------\n");
}
