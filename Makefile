CC = gcc
CFLAGS = -Wall -pthread
TARGET = programa
OBJS = main.o sala.o

all: build

build: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

main.o: main.c sala.h
	$(CC) $(CFLAGS) -c main.c

sala.o: sala.c sala.h
	$(CC) $(CFLAGS) -c sala.c

run: build
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all build run clean