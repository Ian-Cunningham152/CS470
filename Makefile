cc = gcc
CFLAGS = -Wall
myshell: CPUScheduler.c
	$(CC) $(CFLAGS) CPUScheduler.c -o CPUScheduler

clean:
	rm -f CPUScheduler
