CC = gcc
WIN_CC = x86_64-w64-mingw32-gcc

CFLAGS = -Wall -Wextra

all: server.out client.out client.exe 

server.out: server.c my_lib.c
	$(CC) $(CFLAGS) server.c my_lib.c -o server.out 

client.out: client.c my_lib.c
	$(CC) $(CFLAGS) client.c my_lib.c -o client.out

client.exe: client_win.c my_lib.c
	$(WIN_CC) $(CFLAGS) client_win.c my_lib.c -o client.exe -lws2_32

clean:
	rm -f *.out *.exe

.PHONY: all clean