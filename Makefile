CC = gcc
CFLAGS = -Wall -g

all: Ian_testFS

Ian_testFS.o: Ian_testFS.c Ian_libFC.h 
	$(CC) $(CFLAGS) -c Ian_testFS.c
Ian_libFS.o: Ian_libFS.c Ian_libFC.h 
	$(CC) $(CFLAGS) -c Ian_libFS.c
Ian_testFS: Ian_testFS.o Ian_libFS.o 
	$(CC) $(CFLAGS) -o Ian_testFS Ian_testFS.o Ian_libFS.o

clean:
	rm -f *.o Ian_testFS