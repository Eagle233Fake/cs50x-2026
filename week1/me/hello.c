#include <stdio.h>
#include <stdlib.h>

int main(void) {
    printf("What's your name? ");
    char *s = malloc(1000);
    scanf("%s", s);
    printf("hello, %s\n", s);
    free(s);
    return 0;
}