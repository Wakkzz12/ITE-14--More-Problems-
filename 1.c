#include <stdio.h>
#include <string.h>

#define MAX_PRODUCTS 50
#define MAX_NAME_LENGTH 100

void sorting(char names[MAX_PRODUCTS][MAX_NAME_LENGTH], float price[], int size){
    for (int i = 0; i < size - 1; i++){
        for (int j = 0; j < size - i - 1; j++){
            if (price[j] > price[j + 1]) {
                float temp_price = price[j];
                price[j] = price[j + 1];
                price[j + 1] = temp_price;

                char temp_name[MAX_NAME_LENGTH];
                strcpy(temp_name, names[j]);
                strcpy(names[j], names[j + 1]);
                strcpy(names[j + 1], temp_name);
            }
        }
    }
}

void display_high_low(char names[MAX_PRODUCTS][MAX_NAME_LENGTH], float price[], int size) {
    sorting(names, price, size);

    printf("\nRank list:\n");
    for (int i = 0; i < size; i++) {
        printf("%s: %.2f\n", names[i], price[i]);
    }

    if(size > 0){
        printf("The highest price product is: %s\n", names[size-1]);

        printf("The lowest price product is: %s\n", names[0]);
    }
}

int main(){
    float price[MAX_PRODUCTS];
    char names[MAX_PRODUCTS][MAX_NAME_LENGTH];
    int size;

    printf("Enter the number of products (max %d): ", MAX_PRODUCTS);
    scanf("%d", &size);

    for (int i = 0; i < size; i++) {
        printf("Enter the name of product no.%d: ", i + 1);
        scanf("%s", names[i]);

        printf("Enter the price of product: ");
        scanf("%f", &price[i]);
    }

    display_high_low(names, price, size);
    return 0;
}
