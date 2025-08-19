/* 
 * set.c - 'set' module
 *
 * based on the 'bag' module.
 * see set.h for more information.
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "set.h"

/**************** file-local global variables ****************/
/* none */

/**************** local types ****************/
typedef struct setnode {
  char *key;                  // pointer to key
  void *item;                 // pointer to data for this item
  struct setnode *next;       // link to next node
} setnode_t;

/**************** global types ****************/
typedef struct set {
  struct setnode *head;       // head of the list of set
} set_t;

/**************** global functions ****************/
/* that is, visible outside this file */
/* see set.h for comments about exported functions */

/**************** local functions ****************/
/* not visible outside this file */
static setnode_t *setnode_new(char *key, void *item);

/**************** set_new() ****************/
/* see set.h for description */
set_t *
set_new(void)
{
  set_t *set = malloc(sizeof(set_t));

  if (set == NULL) {
    return NULL;              // error allocating set
  } else {
    // initialize contents of set structure
    set->head = NULL;
    return set;
  }
}

/**************** set_insert() ****************/
/* see set.h for description */
bool
set_insert(set_t *set, const char *key, void *item)
{
    if (set != NULL && key != NULL && item != NULL) {
        if (set_find(set, key) != NULL) {
            return false;           // key already exists
        }
        char *copy = malloc(sizeof(char) * (strlen(key) + 1));
        if (copy == NULL) {
            return false;           // error allocating space for copy of key
        }
        strcpy(copy, key);
        setnode_t *node = setnode_new(copy, item);
        if (node == NULL) {
            return false;           // error allocating space for new node
        }
        // add it to head of list
        node->next = set->head;
        set->head = node;
        return true;
    }
    return false;
}


/**************** setnode_new ****************/
/* Allocate and initialize a setnode */
static setnode_t * // not visible outside this file
setnode_new(char *key, void *item)
{
    setnode_t *node = malloc(sizeof(setnode_t));
    
    if (node == NULL) {
        // error allocating memory for node; return error
        return NULL;
    } else {
        node->key = key;
        node->item = item;
        node->next = NULL;
        return node;
    }
}

/**************** set_find() ****************/
/* see set.h for description */
void *
set_find(set_t *set, const char *key)
{
    if (set != NULL && key != NULL) {
        for (setnode_t *node = set->head; node != NULL; node = node->next) {
            if (strcmp(node->key, key) == 0) {
                return node->item;
            }
        }
    }
    return NULL;
}

/**************** set_print() ****************/
/* see set.h for description */
void
set_print(set_t *set, FILE *fp, 
               void (*itemprint)(FILE *fp, const char *key, void *item) )
{
    if (fp != NULL) {
        if (set != NULL) {
            fputc('{', fp);
            for (setnode_t *node = set->head; node != NULL; node = node->next) {
                // print this node
                if (itemprint != NULL) { // print the node's item
                    (*itemprint)(fp, node->key, node->item);
                    fputc(',', fp);
                }
            }
            fputc('}', fp);
        } else {
            fputs("(null)", fp);
        }
    }
}

/**************** set_iterate() ****************/
/* see set.h for description */
void
set_iterate(set_t *set, void *arg,
                 void (*itemfunc)(void *arg, const char *key, void *item) )
{
    if (set != NULL && itemfunc != NULL) {
        // call item func with arg, on each item
        for (setnode_t *node = set->head; node != NULL; node = node->next) {
            (*itemfunc)(arg, node->key, node->item);
        }
    }
}

/**************** set_delete() ****************/
/* see set.h for description */
void
set_delete(set_t *set, void (*itemdelete)(void *item) )
{
    if (set != NULL) {
        for (setnode_t *node = set->head; node != NULL; ) {
            if (itemdelete != NULL) {           // if possible...
                (*itemdelete)(node->item);      // delete node's item
            }
            free(node->key);
            setnode_t *next = node->next;       // remember what comes next
            free(node);                         // free the node
            node = next;                        // and move on to next
        }
        free(set);
    }
}