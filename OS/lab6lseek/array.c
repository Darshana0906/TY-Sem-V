#include "array.h"
#include <stdio.h>

void print_array(){
    int arr[] = {1,2,3,4,5,6,7,8,9,10};

    int size = sizeof(arr)/sizeof(arr[0]);
    printf("\nArray: ");
    for(int i=0; i<size; i++){
        printf("%d ", arr[i]);
    }
    return;
}