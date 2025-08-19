# Makefile for 'counters' module

PROG = counterstest
OBJS = counterstest.o counters.o ../lib/memory.o 
LIBS =

# uncomment the following to turn on verbose memory logging
#TESTING=-DMEMTEST

CFLAGS = -Wall -pedantic -std=c11 -ggdb $(TESTING) -I../lib
CC = gcc
MAKE = make

$(PROG): $(OBJS)
	$(CC) $(CFLAGS) $^ $(LIBS) -o $@

counterstest.o: counters.h
counters.o: counters.h

.PHONY: test valgrind clean

# expects a file `test.keys` to exist; it can contain any numbers.
test: $(PROG) test.keys
	./$(PROG) < test.keys

# expects a file `test.keys` to exist; it can contain any numbers.
valgrind: $(PROG) test.keys
	valgrind --leak-check=full --show-leak-kinds=all ./$(PROG) < test.keys

clean:
	rm -rf *.dSYM  # MacOS debugger info
	rm -f *~ *.o
	rm -f $(PROG)

