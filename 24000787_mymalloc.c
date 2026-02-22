#include <stdio.h>
#include "24000787_mymalloc.h"

#define MEMORY_SIZE 25000

static unsigned char memory[MEMORY_SIZE];

typedef struct block{
    unsigned int size;
    unsigned int free;
} block_y;

static int initialized = 0;

//Initialize memory with one big free block

void init_memory()
{
    block_y *first = (block_y *)memory;
    first->size = MEMORY_SIZE - sizeof(block_y);
    first->free = 1;
    initialized = 1;
}

void *MyMalloc(size_y size)
{
    if(size == 0) 
    {
        return NULL;
    }

    if(initialized == 0)
    {
        init_memory();
    }

    unsigned char *ptr = memory;

    while (ptr < memory + MEMORY_SIZE)
    {
        block_y *block = (block_y *)ptr;

        if (block->free && block->size >= size)
        {
            //Split block if there is enough space
            if (block->size >= size + sizeof(block_y) + 1)
            {
                block_y *new_block = (block_y *)(ptr + sizeof(block_y) + size);

                new_block->size = block->size - size - sizeof(block_y);
                new_block->free = 1;

                block->size = size;
            }

            block->free = 0;
            return ptr + sizeof(block_y);
        }
        ptr += sizeof(block_y) + block->size;
    }
    return NULL; //no space
}

void MyFree(void *ptr)
{
    if (ptr == 0)
    {
        return;
    }

    block_y *block = (block_y *)((unsigned char *)ptr - sizeof(block_y));

    block->free = 1;
}