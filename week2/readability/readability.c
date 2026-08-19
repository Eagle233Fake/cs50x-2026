#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

long double compute_index(int word_count, int sentence_count, int char_count) {
    long double L = (long double) char_count / word_count * 100;
    long double S = (long double) sentence_count / word_count * 100;
    return 0.0588 * L - 0.296 * S - 15.8;
}

int main(void) {
    char s[50000];
    printf("Text: ");
    if (fgets(s, sizeof(s), stdin) == NULL) {
        return 1;
    }

    int len = strlen(s);
    int word_count = 0, sentence_count = 0, char_count = 0;
    for (int i = 0; i < len; i++) {
        if (isspace(s[i])) {
            word_count++;
        } else if (s[i] == '!' || s[i] == '?' || s[i] == '.') {
            sentence_count++;
        } else if (isalpha(s[i])) {
            char_count++;
        }
    }

    long double index = compute_index(word_count, sentence_count, char_count);
    int index2 = round(index);
    if (index2 < 1) {
        printf("Before Grade 1\n");
    } else if (index2 > 16) {
        printf("Grade 16+\n");
    } else {
        printf("Grade %d\n", index2);
    }

    return 0;
}