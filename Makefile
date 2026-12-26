CC = gcc

CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g
CPPFLAGS = -Iinclude

SAN_FLAGS = -fsanitize=address,undefined -fno-omit-frame-pointer

BUILD_DIR = build

TESTS = test_allocator \
    	test_free \
        test_calloc \
        test_realloc \
        test_realloc_edges \
        test_realloc_inplace \
		test_realloc_inplace_split \
        test_coalesce \
        test_coalesce_order \
        test_fragmentation \
        test_fragmentation_stress \
        test_repeated \
        test_cleanup \
        test_alignment

TARGETS = $(addprefix $(BUILD_DIR)/,$(TESTS))

.PHONY: all clean test

all: $(TARGETS)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/test_%: src/my_malloc.c tests/test_%.c include/my_malloc.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CPPFLAGS) $< $(word 2,$^) -o $@

test: all
	@set -e; for t in $(TARGETS); do echo "Running $$t"; ./$$t; done

clean:
	rm -rf $(BUILD_DIR)

.PHONY: sanitize

SAN_TARGETS = $(addprefix $(BUILD_DIR)/san_,$(TESTS))

sanitize: $(SAN_TARGETS)
	@set -e; for t in $(SAN_TARGETS); do echo "Running $$t"; ./$$t; done

$(BUILD_DIR)/san_%: src/my_malloc.c tests/%.c include/my_malloc.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CPPFLAGS) $(SAN_FLAGS) $< $(word 2,$^) -o $@

.PHONY: demo

demo: $(BUILD_DIR)/demo

$(BUILD_DIR)/demo: src/my_malloc.c examples/demo.c include/my_malloc.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CPPFLAGS) src/my_malloc.c examples/demo.c -o $@