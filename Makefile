CC := gcc
CFLAGS := -std=c11
CFLAGS += -Wall
CFLAGS += -Wextra
CFLAGS += -Wpedantic
CFLAGS += -g
CFLAGS += -Iinclude

SRC := src/bst.c
TEST := tests/main.c

OBJ := $(SRC:.c=.o)
OBJ += $(TEST:.c=.o)

TARGET := bst

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $@

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

tests/%.o: tests/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

run : all
	./$(TARGET)

.PHONY: all clean run
