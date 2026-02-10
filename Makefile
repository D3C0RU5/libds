CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c17
INCLUDES = -Iinclude -Itests/unity

SRC = src/array.c
UNITY = tests/unity/unity.c
TESTS = tests/test_array.c

TARGET = test_array

all: $(TARGET)

$(TARGET):
	$(CC) $(CFLAGS) $(INCLUDES) $(SRC) $(UNITY) $(TESTS) -o $(TARGET)

clean:
	rm -f $(TARGET)