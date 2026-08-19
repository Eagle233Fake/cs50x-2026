#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: ./substitution key\n");
        return 1;
    }

    if (strlen(argv[1]) != 26) {
        printf("Key must contain 26 characters.\n");
        return 1;
    }   

    char *key = argv[1];
    bool check[26] = {false};
    for (int i = 0; i < 26; i++) {
        if (!isalpha(key[i])) {
            printf("Key must contain 26 characters.\n");
            return 1;
        }
        key[i] = toupper(key[i]);
        check[key[i] - 'A'] = true;
    }

    for (int i = 0; i < 26; i++) {
        if (!check[i]) {
            printf("Key must contain 26 characters.\n");
            return 1;
        }
    }

    printf("plaintext: ");
    char plaintext[50000], ciphertext[50000];
    if (fgets(plaintext, sizeof(plaintext), stdin) == NULL) {
        return 1;
    }

    for (int i = 0; i < strlen(plaintext); i++) {
        if (!isalpha(plaintext[i])) {
            ciphertext[i] = plaintext[i];
            continue;
        }

        if (isupper(plaintext[i])) {
            ciphertext[i] = key[plaintext[i] - 'A'];
        } else {
            ciphertext[i] = tolower(key[plaintext[i] - 'a']);
        }
    }

    printf("ciphertext: %s\n", ciphertext);
    return 0;
}