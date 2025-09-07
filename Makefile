CC				= gcc
CFLAGS			= -W -Wall -Werror -fPIC -O2
CFLAGS_TEST		= -W -Wall -Werror
CPPFLAGS		= -Iinclude/c-nostalgia
CPPFLAGS_TEST	= -Iinclude/c-nostalgia -Itest
LDFLAGS			= -shared

SRC_DIR			= src
BUILD_DIR		= build
TEST_DIR		= tests

# Options:
# 	List: single | double
LIST_IMPL		?= single

LIST_SRC		= $(SRC_DIR)/list/list_$(LIST_IMPL).c

SRCS			= $(LIST_SRC)

TARGET_LIB		= libc-nostalgia.so

OBJS 			= $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRCS))

TEST_SRCS		= $(SRC_DIR)/list/list_single.c
TEST_EXECS		= $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/test_%, $(TEST_SRCS))

# Shared lib targets

all: $(TARGET_LIB)

$(TARGET_LIB): $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

# Testing targets

test: $(TEST_EXECS)
	@echo "Running tests..."
	@for test_exec in $(TEST_EXECS); do \
		./$$test_exec || exit 1; \
	done

$(BUILD_DIR)/test_%: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	@echo "[CC] $@"
	@$(CC) $(CFLAGS_TEST) $(CPPFLAGS_TEST) -DCN_TESTS $< -o $@


# Other targets

clean:
	rm -rfv $(TARGET_LIB) $(BUILD_DIR)

.PHONY: all clean test
