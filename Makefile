CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -fPIC -O2 -Iinclude
LDFLAGS = -shared
SANITIZE_FLAGS = -fsanitize=address,undefined -g

BUILD_DIR = build
LIBRARY = libsparse.dll
TEST_BIN = test_sparse.exe

LIB_SRC = src/sparse_vector.c
TEST_SRC = tests/test_sparse.c

LIB_OBJ = $(BUILD_DIR)/sparse_vector.o
TEST_OBJ = $(BUILD_DIR)/test_sparse.o

.PHONY: all clean shared app test run py-test syntax analyze sanitize docs-html docs-pdf

all: shared app

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

shared: $(BUILD_DIR) $(LIBRARY)

$(LIBRARY): $(LIB_OBJ)
	$(CC) $(LDFLAGS) -o $@ $^

$(BUILD_DIR)/%.o: src/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

app: $(BUILD_DIR) $(TEST_BIN)

$(TEST_BIN): $(TEST_OBJ) $(LIBRARY)
	$(CC) -o $@ $(TEST_OBJ) -L. -lsparse -lm

$(BUILD_DIR)/test_sparse.o: $(TEST_SRC) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

test: app
	$(TEST_BIN)

py-test: shared
	python python/test_sparse.py

run: app
	$(TEST_BIN)

syntax:
	$(CC) -fsyntax-only $(CFLAGS) $(LIB_SRC)
	$(CC) -fsyntax-only $(CFLAGS) $(TEST_SRC)
	@echo "Syntax check passed!"

analyze:
	mkdir -p reports
	cppcheck --enable=all --suppress=missingIncludeSystem -Iinclude $(LIB_SRC) $(TEST_SRC) 2> reports/cppcheck.txt || true
	@echo "Analysis results saved to reports/cppcheck.txt"
	@cat reports/cppcheck.txt

sanitize: CFLAGS += $(SANITIZE_FLAGS)
sanitize: clean app
	$(TEST_BIN)

docs-html:
	doxygen Doxyfile
	@echo "HTML documentation generated in docs/html/"

docs-pdf:
	cd docs/latex && make && mv refman.pdf ../sparse_vector.pdf
	@echo "PDF documentation generated in docs/sparse_vector.pdf"

clean:
	rm -rf $(BUILD_DIR) $(LIBRARY) $(TEST_BIN) docs/html docs/latex
	del /Q *.pyc 2>nul || true