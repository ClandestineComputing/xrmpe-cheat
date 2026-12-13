#ifndef STUFF_H
#define STUFF_H

#include <stdbool.h>
#include <stdint.h>

intptr_t getAddress(intptr_t, int32_t[], int32_t);
bool hook(void*, void*, int32_t);
void unhook(int32_t*, void*, int32_t);
void jnz2jmp(void*);
void* trampolineHook(void*, void*, int32_t);
void nop(void*, int32_t);

#endif