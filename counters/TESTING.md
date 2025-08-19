### Functionality test

Various functionality tests are conducted in counterstest.c:

* TEST 1: creating an empty counters
* TEST 2: Testing `counters_iterate()`
* TEST 3: Adding nodes, both valid and invalid, into a valid counters
* TEST 4: Setting a counter for a specific key to an arbitrary value
* TEST 5: Testing `counters_get()` with a nonexistent key
* TEST 6: Inserting valid key into null counters
* TEST 7: Inserting invalid key into valid counters
* TEST 8: Inserting invalid key into null counters
* TEST 9: Printing nodes in a valid counters
* TEST 10: Deleting a valid counters

* OPTIONAL TEST: By including 50 at least once in stdin, the `counters_add()` for a key of 50 will demonstrate how the key's counter is incremented instead of a counter being initially formed for a key of 50 (and vice versa)


#### Functionality test output
```bash
$ make clean; make test
./counterstest < test.keys
Count of keys (should be zero): 0
testing counters_add...
Count of unique non-negative keys: 100
adding key of 50 if not already added...
getting count for key of 50...
count: 8
setting value of counter for key of 50 to 100...
should print 1 (true): 1
count: 100
given no key of 2000, should print 0: 0
test with null counters, good key...
test with negative key...
test with null counters, negative key...
The counters:
{28=8,61=9,37=12,52=6,60=7,34=10,36=5,25=15,26=2,38=7,89=9,72=9,21=6,71=4,14=10,33=9,40=12,47=9,65=9,54=9,67=7,3=12,73=9,55=7,77=11,30=8,9=7,62=10,76=7,99=10,24=11,1=10,43=7,98=11,35=10,85=11,96=16,41=7,97=11,18=14,19=8,49=10,57=11,87=11,15=11,13=6,22=16,17=10,27=11,88=8,6=9,32=8,46=12,31=13,58=12,50=100,39=10,23=15,20=15,16=7,45=10,42=14,44=8,51=9,2=4,53=11,91=6,92=15,68=9,93=6,63=9,7=12,84=11,78=7,80=8,74=6,70=9,69=11,66=11,95=10,48=19,4=10,82=15,12=9,64=14,83=10,86=18,8=9,79=9,11=14,56=18,81=16,10=7,94=16,75=9,29=9,5=9,59=11,100=8,90=11,}
delete the counters...
```

The above output excludes the compilation output with `gcc`.


### Memory test
```bash
$ make clean; make valgrind
==4804== 
==4804== HEAP SUMMARY:
==4804==     in use at exit: 0 bytes in 0 blocks
==4804==   total heap usage: 103 allocs, 103 frees, 10,824 bytes allocated
==4804== 
==4804== All heap blocks were freed -- no leaks are possible
==4804== 
==4804== For counts of detected and suppressed errors, rerun with: -v
==4804== ERROR SUMMARY: 0 errors from 0 contexts (suppressed: 0 from 0)
```

The above output excludes the compilation output and the test program's normal output.