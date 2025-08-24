CC = gcc
CFLAGS = -Wall -g

all: client server relay

client: client.c packet.h
	$(CC) $(CFLAGS) client.c -o client

server: server.c packet.h
	$(CC) $(CFLAGS) server.c -o server

relay: relay.c packet.h
	$(CC) $(CFLAGS) relay.c -o relay

clean:
	rm -f client server relay *.o
