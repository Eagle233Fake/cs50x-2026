#include <ctype.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

int todigit(char c) {
    return c - '0';
}

int main(void) {
    while (true) {
        printf("Number: ");
        char *id = malloc(sizeof(char) * 30);
        scanf("%s", id);

        int len = strlen(id);
        int sum_single = 0, sum_double = 0;
        bool is_valid = false;
        for (int i = len - 1; i >= 0; i--) {
            if (!isdigit(id[i])) {
                continue;
            }

            int num = todigit(id[i]);

            if ((len - i) % 2) {
                sum_single += num;
            } else {
                if (num * 2 >= 10) {
                    sum_double += 1 + (num * 2) % 10;
                } else {
                    sum_double += num * 2;
                }
            }
        }
        int sum = sum_single + sum_double;
        if (sum % 10 == 0) {
            is_valid = true;
        }
        // printf("%d %d %d", sum_double, sum_single, sum);

        if (!is_valid) {
            printf("INVALID\n");
            break;
        }

        if (len == 15 && id[0]== '3' && (id[1] == '4' || id[1] == '7')) {
            printf("AMEX\n");
        } else if (len == 16 && id[0] == '5' && (id[1] >= '1' && id[1] <= '5')) {
            printf("MASTERCARD\n");
        } else if ((len == 16 || len == 13) && id[0] == '4') {
            printf("VISA\n");
        } else {
            printf("INVALID\n");
        }
        break;
    }
    return 0;
}