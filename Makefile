CC=gcc
CFLAGS=-Wall -Wextra -Wpedantic -g -fsanitize=address,undefined

pong:pong.c
	$(CC) $(CFLAGS) pong.c -o pong

clean:
	$(RM) pong
