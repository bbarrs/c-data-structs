# hashtable

A `hashtable` is a set of _(key,item)_ pairs. It acts just like a `set`, but is far more efficient for large collections.

### Usage

The *hashtable* module, defined in `hashtable.h` and implemented in `hashtable.c`, implements a set of `void*` with `char*` keys, and exports the following functions:

```c
hashtable_t *hashtable_new(const int num_slots);
bool hashtable_insert(hashtable_t *ht, const char *key, void *item);
void *hashtable_find(hashtable_t *ht, const char *key);
void hashtable_print(hashtable_t *ht, FILE *fp,
                     void (*itemprint)(FILE *fp, const char *key, void *item));
void hashtable_iterate(hashtable_t *ht, void *arg,
               void (*itemfunc)(void *arg, const char *key, void *item) );
void hashtable_delete(hashtable_t *ht, void (*itemdelete)(void *item) );
```

### Implementation

We implement this hashtable as an array of pointers to sets.
The *hashtable* itself is represented as a `struct hashtable` containing an array of pointers to sets, initialized empty, and the number of slots to be used for the *hashtable*.

Each *set* in the *hashtable* is of `struct set`.

To insert an item into the hashtable, we hash the key given using Jenkins' Hash and insert the item and key into the set mapped by the hash value using `set_insert`.

The `hashtable_find` method returns the item associated with the given key by hashing the key, finding the corresponding set, and using `set_find` to return the item associated with the key in that set.

The `hashtable_print` method prints the entire table by iterating through every set (as designated by the number of slots). In every set, the method passes the `itemprint` function to `set_print`. As a result, every set in the hashtable is on its own line, with every node of each set being iterated through using `set_print`. 

The `hashtable_iterate` method iterates through every set, calling `set_iterate` on each set to scan the linked list and use the `itemfunc` function on each item.

The `hashtable_delete` method iterates through every set, calling `set_delete` on each set, which calls the `itemdelete` function on each item by scanning the linked list, and frees the setnode keys, and frees the setnodes themselves as the method proceeds. The `set_delete` method concludes by freeing the `struct set`.
Once the method is done iterating through every set, the method concludes by freeing the array of pointers to sets and by freeing the `struct hashtable`.

### Assumptions

Beyond those that are clear from the spec...

`itemprint` is expected to print a single (key, item) pair, on each item.

`hashtable_print` prints out in format: "slot #1: {(key, item),(key, item),(key, item), ...} where the number corresponds to the set being scanned and each set is on a new line.

### Files

* `Makefile` - compilation procedure
* `hashtable.h` - the interface for hashtable
* `hashtable.c` - the implementation of hashtable
* `hashtabletest.c` - unit test driver
* `TESTING.md` - testing results
* `jhash.h` - the interface for Jenkins' Hash
* `jhash.c` - the implementation of Jenkins' Hash

There is no need to use any additional test inputs or test scripts as all methods are sufficiently tested through hardcode in `hashtabletest.c`.

### Compilation

To compile, simply `make hashtable.o`.

### Testing

The `hashtabletest.c` program tests the `hashtable` module by using hardcoded tests to insert keys and items and test all methods as well as their error and edge cases.

To test, simply `make test`.

To test with valgrind, `make valgrind`.