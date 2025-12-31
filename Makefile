CC = gcc
CFLAGS = -Wall -Wextra -pedantic
LDFLAGS = -lncurses

TARGET = snake
SRC = snake.c

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC) $(LDFLAGS)

clean:
	rm -f $(TARGET)
