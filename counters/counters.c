/* 
 * counters.c - 'counters' module
 *
 * based on the'bag' module.
 * see counters.h for more information.
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "counters.h"
#include "memory.h"

/**************** file-local global variables ****************/
/* none */

/**************** local types ****************/
typedef struct countersnode {
  int key;                         // key
  int counter;                     // specific count
  struct countersnode *next;       // link to next node
} countersnode_t;

/**************** global types ****************/
typedef struct counters {
  struct countersnode *head;       // head of the list of counters
} counters_t;

/**************** global functions ****************/
/* that is, visible outside this file */
/* see counters.h for comments about exported functions */

/**************** local functions ****************/
/* not visible outside this file */
static countersnode_t *countersnode_new(int key);

/**************** counters_new() ****************/
/* see counters.h for description */
counters_t *
counters_new(void)
{
  counters_t *counters = count_malloc(sizeof(counters_t));

  if (counters == NULL) {
    return NULL;              // error allocating counters
  } else {
    // initialize contents of counters structure
    counters->head = NULL;
    return counters;
  }
}

/**************** counters_add() ****************/
/* see counters.h for description */
int
counters_add(counters_t *ctrs, const int key)
{
    if (ctrs != NULL && key >= 0) {
        for (countersnode_t *curr_node = ctrs->head; curr_node != NULL;
        curr_node = curr_node->next) {
            if (curr_node->key == key) {
                (curr_node->counter)++;
                return curr_node->counter;
            }
        }
        // key does not yet exist
        countersnode_t *new = countersnode_new(key);
        if (new == NULL) {
            return 0; // return 0 if error allocating space for new node
        }
        // add it to the head of the list
        new->next = ctrs->head;
        ctrs->head = new;
        new->counter = 1;
        return new->counter;
    }
    return 0;
}


/**************** countersnode_new ****************/
/* Allocate and initialize a countersnode */
static countersnode_t * // not visible outside this file
countersnode_new(int key)
{
    countersnode_t *node = count_malloc(sizeof(countersnode_t));
    
    if (node == NULL) {
        // error allocating memory for node; return error
        return NULL;
    } else {
        node->counter = 1;
        node->key = key;
        node->next = NULL;
        return node;
    }
}

/**************** counters_get() ****************/
/* see counters.h for description */
int
counters_get(counters_t *ctrs, const int key)
{
    if (ctrs != NULL && key >= 0) {
        for (countersnode_t *curr_node = ctrs->head; curr_node != NULL;
        curr_node = curr_node->next) {
            if (curr_node->key == key) {
                return curr_node->counter;
            }
        }
    }
    return 0;
}

/**************** counters_set() ****************/
/* see counters.h for description */
bool
counters_set(counters_t *ctrs, const int key, const int count)
{
    if (ctrs != NULL && key >= 0 && count >= 0){
        for (countersnode_t *curr_node = ctrs->head; curr_node != NULL;
        curr_node = curr_node->next) {
            if (curr_node->key == key) {
                curr_node->counter = count;
                return true;
            }
        }
        // key does not yet exist
        countersnode_t *new = countersnode_new(key);
        if (new == NULL) {
            return 0; // return 0 if error allocating space for new node
        }
        // add it to the head of the list
        new->next = ctrs->head;
        ctrs->head = new;
        new->counter = count;
        return true;
    }
    return false;
}

/**************** counters_print() ****************/
/* see counters.h for description */
void
counters_print(counters_t *ctrs, FILE *fp)
{
    if (fp != NULL) {
        if (ctrs != NULL) {
            fputc('{', fp);
            for (countersnode_t *node = ctrs->head; node != NULL;
            node = node->next) {
                // print key=counter pair
                fprintf(fp, "%d=%d", node->key, node->counter);
                fputc(',', fp);
            }
            fputc('}', fp);
        } else {
            fputs("(null)", fp);
        }
    }
}

/**************** counters_iterate() ****************/
/* see counters.h for description */
void
counters_iterate(counters_t *ctrs, void *arg, 
                      void (*itemfunc)(void *arg, 
                                       const int key, const int count) )
{
    if (ctrs != NULL && itemfunc != NULL) {
        // call item func with arg, on each item
        for (countersnode_t *node = ctrs->head; node != NULL;
        node = node->next) {
            (*itemfunc)(arg, node->key, node->counter);
        }
    }
}

/**************** counters_delete() ****************/
/* see counters.h for description */
void
counters_delete(counters_t *ctrs)
{
    if (ctrs != NULL) {
        for (countersnode_t *node = ctrs->head; node != NULL; ) {
            // no need to free key and counter; they are not dynamically allocated
            countersnode_t *next = node->next;  // remember what comes next
            count_free(node);                   // free the node
            node = next;                        // and move on to next
        }

        count_free(ctrs);
    }

#ifdef MEMTEST
  count_report(stdout, "End of counters_delete");
#endif
}
