// endian, 端序或位元組序byte order
// big-endian: msb lowest address, e.g. network byte order
// little-endian: msb highest address, e.g. x86, x64 processors
#include <stdio.h>

typedef union {
    unsigned long l;
    unsigned char c[4];
} endian_test;

int main() {
    endian_test et;
    et.l = 0x12345678;

    printf("The byte order of this system: ");
    if (et.c[0] == 0x78 && et.c[1] == 0x56 && et.c[2] == 0x34 && et.c[3] == 0x12) {
        printf("little endian");
    }
    else if (et.c[0] == 0x12 && et.c[1] == 0x34 && et.c[2] == 0x56 && et.c[3] == 0x78) {
        printf("big endian");
    }
    else {
        printf("unknown endian");
    }
    printf("\n");
    printf("0x%lX order in memory:\n", et.l);
    for (int i = 0; i < 4; i++) {
        printf("%p: 0x%02X\n", &et.c[i], et.c[i]);
    }

    return 0;
}