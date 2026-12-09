CC = gcc
CFLAGS = -Wall -Wextra -std=c11

TARGET = 3.1
SRC = 3.1.c

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(TARGET)
