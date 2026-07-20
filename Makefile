CC = gcc
CFLAGS = -Wall -O2

all: sentinel

sentinel: src/main.c src/vmx.c
	$(CC) $(CFLAGS) -o sentinel src/main.c src/vmx.c

clean:
	rm -f sentinel
