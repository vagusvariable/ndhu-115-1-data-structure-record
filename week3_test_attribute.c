// 雙層括號，主要是為了方便在不支援該屬性的非 GCC 編譯器中透過巨集（Macro）直接將其安全的消去（Macro out）
// e.g. MSVC
// #ifndef __GNUC__
// #define __attribute__(x)
// #endif

#include <stdio.h>
#include <stdlib.h>

typedef struct user_data {
    char name[10];
    unsigned char age;
    float math;
    float eng;
} u_data_t;

// __attribute__((packed))
// 告訴編譯器取消預設的記憶體對齊最佳化，改用最小的位元組來緊湊排列成員
// 節省記憶體：原本因為對齊而產生的空白填充位元組（Padding）會被移除
struct user_data_packed {
    char name[10];
    unsigned char age;
    float math;
    float eng;
}__attribute__((packed));
typedef struct user_data_packed p_data_t;

// __attribute__((aligned(n)))
// 要求編譯器將該變數或結構體的起始地址對齊到 n 的倍數（n 通常是 2 的次方，如 4、8、16 等）
// 提升效能：符合 CPU 匯流排讀取習慣，讓資料存取速度變快
// 佔用更多空間：如果原本大小不足 n 的倍數，編譯器會在後面自動補上空白（Padding）
struct user_data_align {
    char name[10];
}__attribute__((aligned(16)));
typedef struct user_data_align a_data_t;

int main() {
    u_data_t * ptr_u_data = NULL;
    p_data_t * ptr_data_packed = NULL;
    a_data_t * ptr_data_align = NULL;

    printf("sizeof u_data_t = %ld\n", sizeof(u_data_t));
    printf("sizeof p_data_t = %ld\n", sizeof(p_data_t));
    printf("sizeof a_data_t = %ld\n", sizeof(a_data_t));

    ptr_u_data = malloc(sizeof(u_data_t));
    ptr_data_packed = malloc(sizeof(p_data_t));
    ptr_data_align = malloc(sizeof(a_data_t));
    printf("address of ptr_u_data = %p\n", ptr_u_data);
    printf("address of ptr_data_packed = %p\n", ptr_data_packed);
    printf("address of ptr_data_align = %p\n", ptr_data_align);
    return 0;
}