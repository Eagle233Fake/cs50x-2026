#include <stdio.h>

int main(void) {
    int n;
    do {
        printf("Height: ");
        scanf("%d", &n);
    } while (!(n >= 1 && n <= 8));
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            printf(" ");
        }
        for (int j = 0; j <= i; j++) {
            printf("#");
        }
        printf("  ");
        for (int j = 0; j <= i; j++) {
            printf("#");
        }
        printf("\n");
    }

    return 0;
}