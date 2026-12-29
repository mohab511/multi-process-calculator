CC = gcc
CFLAGS = -Wall -Wextra -std=c11

TARGETS = calculator add sub mul negate

all: $(TARGETS)

calculator: calculator.c
	$(CC) $(CFLAGS) -o calculator calculator.c

add: add.c
	$(CC) $(CFLAGS) -o add add.c

sub: sub.c
	$(CC) $(CFLAGS) -o sub sub.c

mul: mul.c
	$(CC) $(CFLAGS) -o mul mul.c

negate: negate.c
	$(CC) $(CFLAGS) -o negate negate.c

clean:
	rm -f $(TARGETS) *.o

.PHONY: all clean
