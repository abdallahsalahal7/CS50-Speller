
#include <ctype.h>
#include <stdbool.h>
#include <string.h>
#include <strings.h>
#include <stdio.h>
#include<stdlib.h>

#include "dictionary.h"

// Represents a node in a hash table
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

// TODO: Choose number of buckets in hash table
const unsigned int N = 286000;
int I = 0;

// Hash table
node *table[N];

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    // TODO
    node *ptr = table[hash(word)];
    while(ptr != NULL)
    {
        if(strcasecmp(ptr->word, word) == 0)
        {
            return true;
        }
        ptr = ptr->next;
    }
    return false;

}

// Hashes word to a number
unsigned int hash(const char *word)
{
    // TODO: Improve this hash function
    int sum = 0;
    int j = strlen(word);
    for(int i = 0; i < j; i++)
    {
        sum = sum + toupper(word[i]);
    }
    return(sum % N);

}

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    // TODO
    I = 0;
    FILE *source = fopen(dictionary, "r");
    if(source == NULL)
    {
        return false;
    }

    char word[LENGTH + 1];
    while(fscanf(source, "%s", word) != EOF)
    {
        node *n = malloc(sizeof(node));
        if(n == NULL)
        {
            unload();
            fclose(source);
            return false;
        }

        strcpy(n->word, word);
        int i = hash(word);
        I++;
        n->next = table[i];
        table[i] = n;

    }
    fclose(source);
    return true;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{
    // TODO
    return I;
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    node *temp = NULL;
    node *list = NULL;
    for(int i = 0; i < N;i++)
    {
        list = table[i];
        while(list != NULL)
        {
            temp = list->next;
            free(list);
            list = temp;
        }
        table[i] = NULL;
    }
    return true;
}

