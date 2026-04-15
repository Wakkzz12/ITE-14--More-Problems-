#include <stdio.h>


int main(){

    int size;

    printf("Enter the size of your array: ");
    scanf("%d", &size);

    int arr[size];

    printf("Enter %d elements to your array: ");

    int i;

    for(i = 0; i < size; i++){
        scanf("%d", &arr[i]);
    }

    printf("Array: ");

    for(i = 0; i < size; i++){
        printf("%d ", arr[i]);
    }

    return 0;
}
