#ifndef POINTER_UTILS_H
#define POINTER_UTILS_H

#include <windows.h>
#include <cstdint>

// Marking it as inline prevents multiple definition linker errors.
inline uintptr_t RPC(uintptr_t base, const uint32_t offsets[], size_t count) {
    uintptr_t addr = base;
    for (size_t i = 0; i < count; i++) {
        addr += offsets[i];
        if (IsBadReadPtr((void*)addr, sizeof(uintptr_t))) {
            return 0;
        }
        addr = *(uintptr_t*)addr;
        if (addr == 0) {
            return 0;
        }
    }
    return addr;
}

#endif // POINTER_UTILS_H
