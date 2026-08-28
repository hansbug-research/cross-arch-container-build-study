#include <stdio.h>
#include <stdint.h>
int main(void){
    printf("C  ok: sizeof(void*)=%zu  __SIZEOF_LONG__=%d\n", sizeof(void*), __SIZEOF_LONG__);
#if defined(__aarch64__)
    puts("C  arch macro: __aarch64__");
#elif defined(__loongarch64)
    puts("C  arch macro: __loongarch64");
#else
    puts("C  arch macro: OTHER");
#endif
    return 0;
}
