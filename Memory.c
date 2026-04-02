#include <stdio.h>
#include "os.h"

// Simulating 16K of RAM
int RAM[16384]; 
int freeList; 

void Memory_init() {
    freeList = 2048;          // Heap base address in Hack OS
    RAM[freeList] = 14336;    // Length of the initial free block (16384 - 2048)
    RAM[freeList + 1] = 0;    // Next block pointer (0 means null)
    printf("[OS] Memory initialized (Heap starts at 2048).\n");
}

int Memory_peek(int address) {
    return RAM[address];
}

void Memory_poke(int address, int value) {
    RAM[address] = value;
}

int Memory_alloc(int size) {
    int curr = freeList;
    int prev = 0;

    // Search for a free block that is large enough
    while (curr != 0) {
        int length = RAM[curr];
        
        if (length >= size + 1) {
            // Carve out memory from the end of the free block
            RAM[curr] = length - (size + 1); 
            int blockAddr = curr + RAM[curr];
            
            // Set the size of the allocated block just before its data pointer
            RAM[blockAddr] = size + 1; 
            
            return blockAddr + 1; // Return the usable memory address
        }
        prev = curr;
        curr = RAM[curr + 1];
    }
    
    Sys_error(1); // Error 1: Out of Memory
    return 0;
}

void Memory_deAlloc(int objectAddress) {
    int block = objectAddress - 1;
    
    // Append the freed block to the head of the freeList
    RAM[block + 1] = freeList; 
    freeList = block;          
}