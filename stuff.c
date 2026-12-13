#include <windows.h>
#include <stdlib.h>
#include "stuff.h"

intptr_t getAddress(intptr_t address, int32_t offsets[], int32_t size) {

    for (int32_t i = 0; i < size; i++) {

        if (NULL == address) {

            return NULL;

        }

        address = *(intptr_t*)address;
        address += offsets[i];

    }

    return address;

}

bool hook(void* source, void* target, int32_t length) {

    if (length < 5) return false;

    uint32_t oldProtection;
    VirtualProtect(source, length, PAGE_EXECUTE_READWRITE, &oldProtection);

    memset(source, 0x90, length);

    intptr_t relativeAddress = ((intptr_t)target - (intptr_t)source) - 5;

    *(uint8_t*)source = 0xE9;
    *(intptr_t*)((intptr_t)source + 1) = relativeAddress;

    uint32_t tmp;
    VirtualProtect(source, length, oldProtection, &tmp);

    return true;

}

bool unhook(int32_t* source, void* target, int32_t length) {

    uint32_t oldProtection;
    VirtualProtect(target, length, PAGE_EXECUTE_READWRITE, &oldProtection);

    memcpy(target, source, length);

    uint32_t tmp;
    VirtualProtect(target, length, oldProtection, &tmp);

    return true;

}

void jnz2jmp(void* source) {

    uint32_t oldProtection;
    VirtualProtect(source, 1, PAGE_EXECUTE_READWRITE, &oldProtection);

    memset(source, 0xEB, 1);

    uint32_t tmp;
    VirtualProtect(source, 1, oldProtection, &tmp);

}

void* trampolineHook(void* source, void* target, int32_t length) {

    if (length < 5) return 0;

    //dont forget to free this memory my nigger.
    //void* gateway = malloc(length + 5);
    void* gateway = VirtualAlloc(0, length, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
    if (NULL == gateway) {

        printf("Hook failed\n");
        return;

    }

    memcpy(gateway, source, length);

    intptr_t gatewayRelativeAddress = ((intptr_t)source - (intptr_t)gateway) - 5;
    *(char*)((intptr_t)gateway + length) = 0xE9;

    *(intptr_t*)((intptr_t)gateway + length + 1) = gatewayRelativeAddress;

    hook(source, target, length);

    return gateway;
}

void nop(void* source, uint32_t length) {

    uint32_t oldProtection;
    VirtualProtect(source, length, PAGE_EXECUTE_READWRITE, &oldProtection);

    memset(source, 0x90, length);

    uint32_t tmp;
    VirtualProtect(source, length, oldProtection, &tmp);

}
