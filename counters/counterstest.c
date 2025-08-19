/* 
 * counterstest.c - test program for counters module
 *
 * usage: read lines from stdin
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "counters.h"

static void itemcount(void *arg, const int key, const int count);

/* **************************************** */
int main() 
{
  counters_t *counters;
  int keycount = 0;
  bool settertest;
  int key;

  // create counters
  counters = counters_new();
  if (counters == NULL) {
    fprintf(stderr, "counters_new failed\n");
    return 1;
  }

  printf("Count of keys (should be zero): ");
  counters_iterate(counters, &keycount, itemcount);
  printf("%d\n", keycount);  

  printf("testing counters_add...\n");
  // read lines from stdin
  keycount = 0;
  while(scanf("%d", &key) != EOF) {
    counters_add(counters, key);
    keycount++;
  }

  printf("Count of unique non-negative keys: ");
  keycount = 0;
  counters_iterate(counters, &keycount, itemcount);
  printf("%d\n", keycount);  

  printf("adding key of 50 if not already added...\n");
  counters_add(counters, 50);
  printf("getting count for key of 50...\n");
  printf("count: %d\n", counters_get(counters, 50));
  printf("setting value of counter for key of 50 to 100...\n");
  settertest = counters_set(counters, 50, 100);
  printf("should print 1 (true): %d\n", settertest);
  printf("count: %d\n", counters_get(counters, 50));

  printf("given no key of 2000, should print 0: %d\n",
  counters_get(counters, 2000));

  printf("test with null counters, good key...\n");
  counters_add(NULL, 85);
  printf("test with negative key...\n");
  counters_add(counters, -4); 
  printf("test with null counters, negative key...\n");
  counters_add(NULL, -90);

  printf("The counters:\n");
  counters_print(counters, stdout);
  printf("\n");

  printf("delete the counters...\n");
  counters_delete(counters);

  return 0;
}


/* count the total number of keys in counters.
 */
static void itemcount(void *arg, const int key, const int count)
{
  int *nitems = arg;

  if (nitems != NULL)
    (*nitems)++;
}
