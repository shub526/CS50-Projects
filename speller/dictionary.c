// Implements a dictionary's functionality
#include <stdio.h>
#include <ctype.h>
#include <stdbool.h>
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
const unsigned int N = 150000;
int word_count = 0;

// Hash table
node *table[N];

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    // TODO
    unsigned int index = hash(word);
    node *compare = table[index];

    while(compare != NULL)
    {
        if(strcasecmp(compare->word, word) == 0)
        {
            return true;
        }
        compare= compare->next;
    }
    return false;
}

// Hashes word to a number
unsigned int hash(const char *word)
{
    int c = 0;
    unsigned int hash = 150000;
    while((c = *word++))
    {
        hash = hash*11 + tolower(c);
    }
    return hash % N;
}

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    // TODO
    FILE *file = fopen(dictionary, "r");
    if(file == NULL)
    {
        return false;
    }

    char word[LENGTH+1];
    while(fscanf(file, "%s", word) != EOF)
    {
        node *n = malloc(sizeof(node));
        if(n == NULL)
        {
            fclose(file);
            return false;
        }

        strcpy(n->word, word);
        n->next = NULL;
        int index = hash(n->word);
        n->next = table[index];
        table[index] = n;
        word_count++;
    }

    fclose(file);
    return true;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{
    // TODO
    return word_count;
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    // TODO
    for(int i = 0; i<N; i++)
    {
        node *unl = table[i];
        while(unl != NULL)
        {
            node *tmp = unl;
            unl = unl->next;
            free(tmp);
        }
    }
    return true;
}
