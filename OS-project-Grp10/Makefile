CC = gcc
CFLAGS = -Wall -Wextra -Werror
TARGET = allocator
OBJS = main.o allocator.o stats.o

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

main.o: main.c allocator.h stats.h
allocator.o: allocator.c allocator.h
stats.o: stats.c stats.h allocator.h

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET) *~
