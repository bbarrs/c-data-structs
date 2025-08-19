/* 
 * hashtable.c - 'hashtable' module
 *
 * based on the 'bag' module.
 * uses 'set' module.
 * see hashtable.h for more information.
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "hashtable.h"
#include "../set/set.h"
#include "jhash.h"

/**************** file-local global variables ****************/
/* none */

/**************** local types ****************/
/* none */

/**************** global types ****************/
typedef struct hashtable {
  set_t **table;    // array of pointers to sets
  int slots;
} hashtable_t;

/**************** global functions ****************/
/* that is, visible outside this file */
/* see hashtable.h for comments about exported functions */

/**************** local functions ****************/
/* not visible outside this file */
/* none */

/**************** hashtable_new() ****************/
/* see hashtable.h for description */
hashtable_t *
hashtable_new(const int num_slots)
{
    if (num_slots <= 0) {
        return NULL;
    }
    hashtable_t *ht = malloc(sizeof(hashtable_t));

    if (ht == NULL) {
        return NULL;                    // error allocating hashtable
    } else {
        // initialize contents of hashtable structure
        ht->table = calloc(num_slots, sizeof(set_t*));
        ht->slots = num_slots;

        for (int i = 0; i < num_slots; i++) {
            ht->table[i] = set_new();   // initialize all sets
        }

        return ht;
    }
}

/**************** hashtable_insert() ****************/
/* see hashtable.h for description */
bool
hashtable_insert(hashtable_t *ht, const char *key, void *item)
{
    if (ht != NULL && key != NULL && item != NULL) {
        int hash = JenkinsHash(key, ht->slots);
        if (!set_insert(ht->table[hash], key, item)) {
            return false;   // key already exists or other error
        }
        return true;        // will only get to this point if insert succeeded
    }
    return false;
}


/**************** hashtable_find() ****************/
/* see hashtable.h for description */
void *
hashtable_find(hashtable_t *ht, const char *key)
{
    if (ht != NULL && key != NULL) {
        int hash = JenkinsHash(key, ht->slots);  // hash value
        // check set designated by hash number for key
        // returns null if no key found; otherwise, returns corresponding item
        return set_find(ht->table[hash], key);
    }
    return NULL;
}

/**************** hashtable_print() ****************/
/* see hashtable.h for description */
void
hashtable_print(hashtable_t *ht, FILE *fp, 
                     void (*itemprint)(FILE *fp, const char *key, void *item) )
{
    if (fp != NULL) {
        if (ht != NULL) {
            for (int i = 0; i < ht->slots; i++) {
                if (itemprint != NULL) {
                    fprintf(fp, "slot #%d: ", i);
                    set_print(ht->table[i], fp, itemprint);
                    fprintf(fp, "\n");
                }
            }
        } else {
            fputs("(null)", fp);
        }
    }
}

/**************** hashtable_iterate() ****************/
/* see hashtable.h for description */
void
hashtable_iterate(hashtable_t *ht, void *arg,
                       void (*itemfunc)(void *arg, const char *key, void *item) )
{
    if (ht != NULL && itemfunc != NULL) {
        // call item func with arg, on each item
        for(int i = 0; i < ht->slots; i++) {
            set_iterate(ht->table[i], arg, itemfunc);
        }
    }
}

/**************** hashtable_delete() ****************/
/* see hashtable.h for description */
void
hashtable_delete(hashtable_t *ht, void (*itemdelete)(void *item) )
{
    if (ht != NULL) {
        for (int i = 0; i < ht->slots; i++) {
            set_delete(ht->table[i], itemdelete);   // delete set
        }
        free(ht->table);                                // free array
        free(ht);                                       // free hash table
    }
}
