#include <stdlib.h>

// recursive
// begin: beginning of sorted continuous array, arbitrary type
// return address of key is present, otherwise return NULL
// compare_func(key, val) return 0 if key == val; 
// return integer greater than 0 if key > val; 
// return integer smaller than 0 if key < val
void * binary_search(const void * key, const void * begin, int length, int element_size, int (*compare_func)(const void *, const void*)) {
    if (length <= 0 || element_size <= 0) {
        return NULL;
    }
    int half_length = length / 2;
    const void * mid = (const char *) begin + half_length * element_size;
    int compare = compare_func(key, mid);

    if (compare == 0) {
        return mid;
    }
    if (compare > 0) {
        const void * new_begin = (const char *) mid + element_size;

        length = length - half_length - 1;
        return binary_search(key, new_begin, length, element_size, compare_func);
    }
    if (compare < 0) {
        length = half_length;
        return binary_search(key, begin, length, element_size, compare_func);
    }
    return NULL;
}