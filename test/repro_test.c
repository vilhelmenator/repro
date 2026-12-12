/* A plain C program on librepro alone: the pinned bits. */
#include "repro_pinned.h"
#include <stdio.h>

int main(void)
{
    uint32_t f_off = 0;
    const uint64_t h = repro_pinned_hash(&f_off);
    const int ok = h == REPRO_PINNED && f_off == 0;
    printf("repro: hash %016llx%s; %u f results are not the double result rounded -> %s\n", (unsigned long long)h,
           h == REPRO_PINNED ? "" : " (not the pinned value)", f_off, ok ? "OK" : "FAILED");
    return !ok;
}
