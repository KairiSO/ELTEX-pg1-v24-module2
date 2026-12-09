CC = gcc
CFLAGS = -Wall -Wextra -std=c11

TARGET = 3.2
SRC = 3.2.c

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(TARGET)
