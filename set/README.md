# set

A `set` maintains an unordered collection of _(key,item)_ pairs; any given _key_ can only occur in the `set` once. It starts out empty and grows as the caller inserts new _(key,item)_ pairs. The caller can retrieve _items_ by asking for their _key_, but cannot remove or update pairs. _Items_ are distinguished by their _key_.

### Usage

The *set* module, defined in `set.h` and implemented in `set.c`, implements a set of `void*` with `char*` keys, and exports the following functions:

```c
set_t *set_new(void);
bool set_insert(set_t *set, const char *key, void *item);
void *set_find(set_t *set, const char *key);
void set_print(set_t *set, FILE *fp,
               void (*itemprint)(FILE *fp, const char *key, void *item) );
void set_iterate(set_t *set, void *arg,
                 void (*itemfunc)(void *arg, const char *key, void *item) );
void set_delete(set_t *set, void (*itemdelete)(void *item) );
```

### Implementation

We implement this set as a linked list.
The *set* itself is represented as a `struct set` containing a pointer to the head of the list; the head pointer is NULL when the set is empty.

Each node in the list is a `struct setnode`, a type defined internally to the module.
Each setnode includes a pointer to `char *key`, a pointer to the `void *item`, and a pointer to the next setnode on the list.

To insert a new item in the set we create a new setnode to hold the `item` and `key`, and insert it at the head of the list.

The `set_find` method returns the item associated with the given key. NULL is returned if the set or key is null, or if the key is not found.

The `set_print` method prints a comma-separated list of items surrounded by {brackets}. It mostly calls the `itemprint` function on each item by scanning the linked list -- the `itemprint` function is responsible for printing (key,item).

The `set_iterate` method calls the `itemfunc` function on each item by scanning the linked list.

The `set_delete` method calls the `itemdelete` function on each item by scanning the linked list, frees the setnode keys, and frees the setnodes themselves as the method proceeds.
It concludes by freeing the `struct set`.

### Assumptions

Beyond those that are clear from the spec...

`set_print` prints out key-item pairs in the format {(key, item),(key, item),(key, item)...}

### Files

* `Makefile` - compilation procedure
* `set.h` - the interface
* `set.c` - the implementation
* `settest.c` - unit test driver
* `TESTING.md` - testing results

There is no need to use any additional test inputs or test scripts as all methods are sufficiently tested through hardcode in `settest.c`.

### Compilation

To compile, simply `make set.o`.

### Testing

The `settest.c` program tests the `set` module by using hardcoded tests to insert keys and items and test all methods as well as their error and edge cases.

To test, simply `make test`.

To test with valgrind, `make valgrind`.
