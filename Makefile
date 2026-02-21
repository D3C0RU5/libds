CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c17
INCLUDES = -Iinclude -Itests/unity

SRC = src/array.c src/single_linked_list.c
UNITY = tests/unity/unity.c

TEST_ARRAY = tests/test_array.c
TEST_SINGLE_LINKED_LIST = tests/test_single_linked_list.c

TARGET_ARRAY = test_array
TARGET_SINGLE_LINKED_LIST= test_single_linked_list

all: $(TARGET_ARRAY) $(TARGET_SINGLE_LINKED_LIST)

$(TARGET_ARRAY):
	$(CC) $(CFLAGS) $(INCLUDES) $(SRC) $(UNITY) $(TEST_ARRAY) -o $(TARGET_ARRAY)

$(TARGET_SINGLE_LINKED_LIST):
	$(CC) $(CFLAGS) $(INCLUDES) $(SRC) $(UNITY) $(TEST_SINGLE_LINKED_LIST) -o $(TARGET_SINGLE_LINKED_LIST)

clean:
	rm -f $(TARGET_ARRAY) $(TARGET_SINGLE_LINKED_LIST)