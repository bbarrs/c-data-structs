# Makefile for 'hashtable' module

PROG = hashtabletest jhash hashtable
OBJS = hashtabletest.o hashtable.o jhash.o ../set/set.o
LIBS =

CFLAGS = -Wall -pedantic -std=c11 -ggdb $(TESTING) -I../lib
CC = gcc
MAKE = make

$(PROG): $(OBJS)
	$(CC) $(CFLAGS) $^ $(LIBS) -o $@

hashtabletest.o: hashtable.h
hashtable.o: hashtable.h ../set/set.h
jhash.o: jhash.h

../set/set.o: ../set/set.h

.PHONY: test valgrind clean

test: $(PROG)
	./$(PROG)

valgrind: $(PROG)
	valgrind --leak-check=full --show-leak-kinds=all ./$(PROG)

clean:
	rm -rf *.dSYM  # MacOS debugger info
	rm -f *~ *.o
	rm -f $(PROG)