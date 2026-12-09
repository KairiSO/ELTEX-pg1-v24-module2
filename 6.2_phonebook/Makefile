CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Iinclude -I/usr/include/postgresql
LDFLAGS = -lpq

SRC_DIR = src
BUILD_DIR = build
LIB_DIR = lib

# Модуль двусвязного упорядоченного списка собирается в динамическую библиотеку.
LIB_SRCS = $(SRC_DIR)/contact_list.c
LIB_OBJS = $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.pic.o, $(LIB_SRCS))
LIB = $(LIB_DIR)/libcontact_list.so

# Остальные модули приложения линкуются с библиотекой.
APP_SRCS = $(filter-out $(LIB_SRCS), $(wildcard $(SRC_DIR)/*.c))
APP_OBJS = $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(APP_SRCS))

TARGET = contact_book

# Приложение ищет библиотеку рядом с собой в каталоге lib.
RPATH = -Wl,-rpath,'$$ORIGIN/$(LIB_DIR)'

.PHONY: all clean

all: $(TARGET)

$(LIB): $(LIB_OBJS) | $(LIB_DIR)
	$(CC) -shared -Wl,-soname,libcontact_list.so -o $@ $(LIB_OBJS)

$(TARGET): $(APP_OBJS) $(LIB)
	$(CC) $(APP_OBJS) -L$(LIB_DIR) -lcontact_list $(RPATH) -o $@ $(LDFLAGS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.pic.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -fPIC -c $< -o $@

$(BUILD_DIR) $(LIB_DIR):
	mkdir -p $@

clean:
	rm -rf $(BUILD_DIR) $(LIB_DIR) $(TARGET)
