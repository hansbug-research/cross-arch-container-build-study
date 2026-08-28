#include <stdio.h>
#include <stdint.h>
/* integer+fp mixed hot loop, ~fixed work */
int main(void){
    volatile uint64_t acc=0; double d=1.0;
    for (uint64_t i=1;i<=60000000ULL;i++){ acc += i*2654435761ULL; acc ^= acc>>13; d = d*1.0000001 + 1e-9; }
    printf("acc=%llu d=%.6f\n",(unsigned long long)acc,d);
    return 0;
}
