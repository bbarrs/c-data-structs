/* 
 * hashtabletest.c - test program for hashtable module
 *
 * usage: run with no arguments; tests using hardcoded tests
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hashtable.h"

static void pairprint(FILE *fp, const char *key, void *item);
static void itemcount(void *arg, const char *key, void *item);

/* **************************************** */
int main() 
{
    const int num_pairs = 9;
    hashtable_t *hashtable;
    int wordcount = 0;
    char *found_item;

    // create a hashtable
    hashtable = hashtable_new(num_pairs);
    if (hashtable == NULL) {
        fprintf(stderr, "hashtable_new failed\n");
        return 1;
    }
    
    printf("Count (should be zero): ");
    hashtable_iterate(hashtable, &wordcount, itemcount);
    printf("%d\n", wordcount); 

    printf("testing hashtable_insert...\n");
    // not using stdin
    wordcount = 0;
    char *names[] = {"John", "Lindsey", "Brian", "Paula", "Stephen", "Daphne",
    "Lionel", "Raphael", "Velma"};
    char *words[] = {"Carrot", "Sock", "Knife", "Gum", "Pencil", "Skateboard",
    "Table", "Flashlight", "Glasses"};

    for (int i = 0; i < num_pairs; i++) {
        hashtable_insert(hashtable, names[i], words[i]);
        wordcount++;
    }

    printf("Count (should be %d): ", wordcount);
    wordcount = 0;
    hashtable_iterate(hashtable, &wordcount, itemcount);
    printf("%d\n", wordcount);

    if (!hashtable_insert(hashtable, NULL, "hello")) {
        printf("This sentence prints because hashtable_insert evaluated "
        "to false, since key is NULL\n");
    }
    if (!hashtable_insert(hashtable, "name", NULL)) {
        printf("This sentence prints because hashtable_insert evaluated "
        "to false, since item is NULL\n");
    }
    if (!hashtable_insert(NULL, "name", "hello")) {
        printf("This sentence prints because hashtable_insert evaluated "
        "to false, since hashtable is NULL\n");
    }
    if (!hashtable_insert(hashtable, "Velma", "hello")) {
        printf("This sentence prints because hashtable_insert evaluated "
        "to false, since key \'Velma\' already exists\n");
    }

    printf("testing hashtable_find...\n");
    found_item = hashtable_find(hashtable, "Velma");
    printf("item for given key, or name (Velma): %s\n", found_item);

    printf("The hashtable:\n");
    hashtable_print(hashtable, stdout, pairprint);
    printf("\n");

    printf("delete the hashtable...\n");
    hashtable_delete(hashtable, NULL);
    // don't need a delete funciton because of harcoded items as char*

    return 0;
}


/* count the non-null items in the hashtable.
 * note here we don't care what kind of item is in hashtable.
 */
static void itemcount(void *arg, const char *key, void *item)
{
  int *nitems = arg;

  if (nitems != NULL && item != NULL)
    (*nitems)++;
}

// print a (key_val, word) pair.
void pairprint(FILE *fp, const char *key, void *item)
{
    const char *name = key;
    char *word = item; 
    if (name == NULL || word == NULL) {
        fprintf(fp, "(null)");
    } else {
        fprintf(fp, "(%s, %s)", name, word); 
    }
}