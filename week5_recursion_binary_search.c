#include <stdio.h>
#include <stdlib.h>

// recursive
// return location of x in given array arr[low..high] is present, otherwise return -1
int binary_search(int arr[], int low, int high, int x) {
    if (high >= low) {
        int mid = (high + low) / 2;

        // if the element is present at the middle
        if (arr[mid] == x) {
            return mid;
        }
        // mid - 1, mid + 1: exclusive of mid
        // if the element is smaller than mid, then it can only be present in left subarray
        if (arr[mid] > x) {
            return binary_search(arr, low, mid - 1, x);
        }
        // if the element is smaller than mid, then it can only be present in right subarray
        return binary_search(arr, mid + 1, high, x);
    }
    // element is not present in array
    return -1;
}

// driver code
int main(int argc, char *argv[]) {
    int arr[] = {2, 3, 4, 10, 40};
    int n = sizeof(arr) / sizeof(arr[0]);
    int x = atoi(argv[1]);
    int result = binary_search(arr, 0, n - 1, x);
    
    printf((result == -1) ? "Element is not present in array\n" : "Element is present at index %d\n", result);
    return 0;
}