CC = gcc
CFLAGE = -Wall -Wextra -std=c99

myshell: myshell.c
	$(CC) $(CFLAGS) myshell.c -o myshell

clean:
	rm -f myshell
