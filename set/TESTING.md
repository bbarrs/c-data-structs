### Functionality test

Various functionality tests are conducted in settest.c: 

* TEST 1: creating an empty set
* TEST 2: inserting nodes into a valid set
* TEST 3: testing `set_iterate()`
* TEST 4: inserting a node with a null item and valid key into a valid set
* TEST 5: inserting a node with a valid item and null key into a valid set
* TEST 6: inserting a node with a valid item and key into a null set
* TEST 7: testing `set_find()`
* TEST 8: printing nodes in a valid set
* TEST 9: deleting a valid set

#### Functionality test output
```bash
$ make clean; make test
./settest
Count (should be zero): 0
testing set_insert...
Count (should be 9 if no duplicate keys. Otherwise, subtract num of duplicates from this number): 9
This sentence prints because set_insert evaluated to false, since key is NULL
This sentence prints because set_insert evaluated to false, since item is NULL
This sentence prints because set_insert evaluated to false, since set is NULL
This sentence prints because set_insert evaluated to false, since key 'Velma' already exists
testing set_find...
item for given key, or name (Velma): Glasses
The set:
{(Velma, Glasses),(Raphael, Flashlight),(Lionel, Table),(Daphne, Skateboard),(Stephen, Pencil),(Paula, Gum),(Brian, Knife),(Lindsey, Sock),(John, Carrot),}
delete the set...
```

The above output excludes the compilation output with `gcc`.

### Memory test
```bash
$ make clean; make valgrind
==35510== 
==35510== HEAP SUMMARY:
==35510==     in use at exit: 0 bytes in 0 blocks
==35510==   total heap usage: 20 allocs, 20 frees, 1,309 bytes allocated
==35510== 
==35510== All heap blocks were freed -- no leaks are possible
==35510== 
==35510== For counts of detected and suppressed errors, rerun with: -v
==35510== ERROR SUMMARY: 0 errors from 0 contexts (suppressed: 0 from 0)
```

The above output excludes the compilation output and the test program's normal output.