### Functionality test

Various functionality tests are conducted in hashtabletest.c: 

* TEST 1: creating an empty hashtable
* TEST 2: inserting keys and their respecitve items into a hashtable
* TEST 3: testing `hashtable_iterate()`
* TEST 4: inserting a null item and valid key into a valid hashtable
* TEST 5: inserting a valid item and null key into a valid hashtable
* TEST 6: inserting a valid item and key into a null hashtable
* TEST 7: testing `hashtable_find()`
* TEST 8: printing the key-item pairs of all nodes in all valid sets in a valid hashtable
* TEST 9: deleting a valid hashtable

#### Functionality test output
```bash
$ make clean; make test
./hashtabletest jhash hashtable
Count (should be zero): 0
testing hashtable_insert...
Count (should be 9 if no duplicate keys. Otherwise, subtract num of duplicates from this number): 9
This sentence prints because hashtable_insert evaluated to false, since key is NULL
This sentence prints because hashtable_insert evaluated to false, since item is NULL
This sentence prints because hashtable_insert evaluated to false, since hashtable is NULL
This sentence prints because hashtable_insert evaluated to false, since key 'Velma' already exists
testing hashtable_find...
item for given key, or name (Velma): Glasses
The hashtable:
slot #0: {}
slot #1: {(Lionel, Table),(Daphne, Skateboard),}
slot #2: {(Raphael, Flashlight),(John, Carrot),}
slot #3: {}
slot #4: {}
slot #5: {}
slot #6: {(Velma, Glasses),}
slot #7: {(Stephen, Pencil),(Brian, Knife),(Lindsey, Sock),}
slot #8: {(Paula, Gum),}

delete the hashtable...
```

The above output excludes the compilation output with `gcc`.

### Memory test
```bash
==13958== 
==13958== HEAP SUMMARY:
==13958==     in use at exit: 0 bytes in 0 blocks
==13958==   total heap usage: 30 allocs, 30 frees, 1,461 bytes allocated
==13958== 
==13958== All heap blocks were freed -- no leaks are possible
==13958== 
==13958== For counts of detected and suppressed errors, rerun with: -v
==13958== ERROR SUMMARY: 0 errors from 0 contexts (suppressed: 0 from 0)
```

The above output excludes the compilation output and the test program's normal output.