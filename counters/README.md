# counters

A `counter set`, or `counters`, is a set of _counters_, each distinguished by an integer _key_. It’s a set - each _key_ can only occur once in the set - but instead of storing _(key,item)_ pairs, it tracks a _counter_ for each __key_. It starts empty. 

### Usage

The *counters* module, defined in `counters.h` and implemented in `counters.c`, implements a a set of integer counters with `int` keys (where keys must be non-negative), and exports the following functions:

```c
counters_t *counters_new(void);
int counters_add(counters_t *ctrs, const int key);
int counters_get(counters_t *ctrs, const int key);
bool counters_set(counters_t *ctrs, const int key, int count);
void counters_print(counters_t *ctrs, FILE *fp);
void counters_iterate(counters_t *ctrs, void *arg,
                      void (*itemfunc)(void *arg, const int key, int count));
void counters_delete(counters_t *ctrs);
```

### Implementation

We implement `counters` as a linked list.
The *counters* itself is represented as a `struct counters` containing a pointer to the head of the list; the head pointer is NULL when the counter set is empty.

Each node in the list is a `struct countersnode`, a type defined internally to the module.
Each `countersnode` includes an `int key`, `int counter`, and a pointer to the next `countersnode` on the list.

To add a new `key` in the counter set we check to see if the `key` is already existing -- if it is, we increment the `counter` of that `key`. Otherwise, we create a new `countersnode` to represent the `key` with a initial count of 1, and insert it at the head of the list.

The `counters_get` method returns the current value of `counter` associated with the given `key`. If there is no `key` found or the counter set is null, 0 is returned.

The `counters_set` method sets the current value of `counter` associated with the given `key`. If the key does not exist yet, it creates a `counter` for it and initializes it to the given value.

The `counters_print` method prints all keys and their respective counters in `key=count` pairs.

The `counters_iterate` method calls the `itemfunc` function on each `countersnode` by scanning the linked list.

The `counters_delete` method scanns the linked list, freeing `countersnodes` as it proceeds.
It concludes by freeing the `struct counters`.

### Assumptions

Beyond those that are clear from the spec...

For `counters_add()`, although it is denoted to "ignore" if `*ctrs` is NULL or if `key` is negative, it is not specifically stated what value to return. However, in `counters.h`, it is mentioned to return 0, so 0 is returned on error.

It is assumed in `counterstest.c` that `stdin` are integers, positive or negative, separated by a space. Although there are likely other manners of using `stdin` that would work with the scanner in the testing file, this is an easy and failproof way of testing. As an example, one might look at `test.keys`. Feel free, however, to try and use negative numbers to test the module.

### Files

* `Makefile` - compilation procedure
* `counters.h` - the interface
* `counters.c` - the implementation
* `counterstest.c` - unit test driver
* `test.keys` - test data
* `TESTING.md` - testing results

### Compilation

To compile, simply `make counters.o`.

### Testing

The `counterstest.c` program reads lines from stdin, stuffs the integers found into a counter set, tests error and edge cases, and deletes the counter set, or `counters`.

To test, simply `make test`.

Try testing with `MEMTEST` by editing Makefile to turn on that flag and then `make test`.

To test with valgrind, `make valgrind`.