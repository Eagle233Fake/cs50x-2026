// Implements a dictionary's functionality

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "dictionary.h"

// Represents a node in a hash table
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

// TODO: Choose number of buckets in hash table
const unsigned int N = 26;

// Hash table
node *table[N];

// Size of dictionary
int dic_size = -1;

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    node *n = table[hash(word)];
    while (n != NULL) {
        if (strcasecmp(n->word, word) == 0) {
            return true;
        }
        n = n->next;
    }

    return false;
}

// Hashes word to a number
unsigned int hash(const char *word)
{
    // TODO: Improve this hash function
    return toupper(word[0]) - 'A';
}

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    FILE *dic = fopen(dictionary, "r");
    if (dic == NULL) {
        printf("Cannot open dictionary.\n");
        return false;
    }

    char buf[LENGTH + 1];
    while (fscanf(dic, "%s", buf) != EOF) {
        if (dic_size == -1) dic_size = 0;
        dic_size++;
        node *n = (node *) malloc(sizeof(node));
        if (n == NULL) {
            return false;
        }
        strcpy(n->word, buf);
        int index = hash(n->word);

        n->next = table[index];
        table[index] = n;
    }

    fclose(dic);

    return true;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{
    if (dic_size == -1) {
        return 0;
    }

    return dic_size;
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    for (int i = 0; i < N; i++) {
        node *n = table[i];
        while (n != NULL) {
            node *next = n->next;
            free(n);
            n = next;
        }
    }
    return true;
}
