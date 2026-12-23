#include <stdio.h>
#include "stats.h"

void print_status(const Memory *m)
{
    const Block *b;
    long long used = 0;
    long long unused = 0;
    long long holes = 0;

    for (b = m->head; b != NULL; b = b->next) {
        printf("Addresses [%lld:%lld] ", b->start, b->start + b->size - 1);
        if (is_free(b)) {
            printf("Unused\n");
            unused += b->size;
            holes++;
        } else {
            printf("Process %s\n", b->owner);
            used += b->size;
        }
    }
    printf("\nTotal allocated bytes: %lld\n", used);
    printf("Total free bytes:      %lld\n", unused);
    printf("Number of holes:       %lld\n", holes);
    printf("Average hole size:     %.2f\n",
           holes > 0 ? (double)unused / (double)holes : 0.0);
}
