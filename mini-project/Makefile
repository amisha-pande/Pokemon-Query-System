CC = gcc
CFLAGS = -Wall -pthread

# Targets
all: client server

client: pqc_client.c pokemon.c
	$(CC) $(CFLAGS) pqc_client.c pokemon.c -o client

server: pps_server.c pokemon.c
	$(CC) $(CFLAGS) pps_server.c pokemon.c -o server

clean:
	rm -f client server
