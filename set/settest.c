/* 
 * settest.c - test program for set module
 *
 * usage: run with no arguments; tests using hardcoded tests
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "set.h"

static void pairprint(FILE *fp, const char *key, void *item);
static void itemcount(void *arg, const char *key, void *item);

/* **************************************** */
int main() 
{
    set_t *set;
    int wordcount = 0;
    char *found_item;

    // create a set
    set = set_new();
    if (set == NULL) {
        fprintf(stderr, "set_new failed\n");
        return 1;
    }
    
    printf("Count (should be zero): ");
    set_iterate(set, &wordcount, itemcount);
    printf("%d\n", wordcount); 

    printf("testing set_insert...\n");
    // not using stdin
    wordcount = 0;
    char *names[] = {"John", "Lindsey", "Brian", "Paula", "Stephen", "Daphne", "Lionel", "Raphael", "Velma"};
    char *words[] = {"Carrot", "Sock", "Knife", "Gum", "Pencil", "Skateboard", "Table", "Flashlight", "Glasses"};

    for (int i = 0; i < 9; i++) {               // 9 hardcoded pairs
        set_insert(set, names[i], words[i]);
        wordcount++;
    }

    printf("Count (should be %d): ", wordcount);
    wordcount = 0;
    set_iterate(set, &wordcount, itemcount);
    printf("%d\n", wordcount);

    if (!set_insert(set, NULL, "hello")) {
        printf("This sentence prints because set_insert evaluated to false, since key is NULL\n");
    }
    if (!set_insert(set, "name", NULL)) {
        printf("This sentence prints because set_insert evaluated to false, since item is NULL\n");
    }
    if (!set_insert(NULL, "name", "hello")) {
        printf("This sentence prints because set_insert evaluated to false, since set is NULL\n");
    }
    if (!set_insert(set, "Velma", "hello")) {
        printf("This sentence prints because set_insert evaluated to false, since key \'Velma\' already exists\n");
    }

    printf("testing set_find...\n");
    found_item = set_find(set, "Velma");
    printf("item for given key, or name (Velma): %s\n", found_item);

    printf("The set:\n");
    set_print(set, stdout, pairprint);
    printf("\n");

    printf("delete the set...\n");
    set_delete(set, NULL);
    // don't need a delete funciton because of harcoded items as char*

    return 0;
}


/* count the non-null items in the set.
 * note here we don't care what kind of item is in set.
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