CC = gcc
CFLAGS = -Wall -Wextra -g

all: inventory inventory_fixed

inventory: inventory.c
	$(CC) $(CFLAGS) -o inventory inventory.c

inventory_fixed: inventory_fixed.c
	$(CC) $(CFLAGS) -pthread -o inventory_fixed inventory_fixed.c

clean:
	rm -f inventory inventory_fixed
