#include <ctype.h>
#include <stdio.h>
#include <string.h>

int compute_score(char *s, int points[]) {
    int len = strlen(s);
    int sum = 0;
    for (int i = 0; i < len; i++) {
        if (isalpha(s[i])) {
            sum += points[tolower(s[i]) - 'a'];
        }
    }
    
    return sum;
}

int main(void) {
    int points[] = {1, 3, 3, 2, 1, 4, 2, 4, 1, 8, 5, 1, 3, 1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10};
    char s1[5000], s2[5000];
    printf("Player 1: ");
    scanf("%s", s1);
    printf("Player 2: ");
    scanf("%s", s2);
    
    int score1 = compute_score(s1, points);
    int score2 = compute_score(s2, points);

    if (score1 > score2) {
        printf("Player 1 wins!\n");
    } else if (score1 < score2) {
        printf("Player 2 wins!\n");
    } else {
        printf("Tie!\n");
    }

    return 0;
}