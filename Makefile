CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2

unionfind: main.c unionfind.c unionfind.h
	$(CC) $(CFLAGS) -o unionfind main.c unionfind.c

clean:
	rm -f unionfind unionfind.exe

.PHONY: clean
