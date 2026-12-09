#include <stdio.h>
#include <stdint.h>

int disco_sstf(const uint16_t *pet, int n, int cabeza);

int main(void) {
    uint16_t libro[]  = {98, 183, 37, 122, 14, 124, 65, 67};
    uint16_t empate[] = {40, 60, 30};

    printf("SSTF libro : %d (esperado 236)\n", disco_sstf(libro, 8, 53));
    printf("SSTF empate: %d (esperado 50)\n",  disco_sstf(empate, 3, 50));
    return 0;
}