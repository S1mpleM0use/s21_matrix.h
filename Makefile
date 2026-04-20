CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11
GCOV_FLAGS = -fprofile-arcs -ftest-coverage
LDFLAGS = -lm
VALGRIND_FLAGS = --trace-children=yes --track-fds=yes --track-origins=yes --leak-check=full --show-leak-kinds=all -s
FSANITIZE_FLAGS = -fsanitize=address -fsanitize=leak -fsanitize=undefined -fsanitize=unreachable

UNAME_S := $(shell uname -s)

ifeq ($(UNAME_S), Darwin)
    CFLAGS += -I/opt/homebrew/include
    LDFLAGS += -L/opt/homebrew/lib
    CHECK_FLAGS = -lcheck -lm -lpthread
else
    CHECK_FLAGS = -lcheck -lm -lpthread -lsubunit
    LCOV_IGNORE_ERRORS = --ignore-errors unused
endif

SRC = s21_calc_complements.c s21_create_matrix.c s21_determinant.c s21_eq_matrix.c s21_inverse_matrix.c s21_matrix_helpers.c s21_mult_matrix.c s21_mult_number.c s21_remove_matrix.c s21_sub_matrix.c s21_sum_matrix.c s21_transpose.c
OBJ = $(SRC:.c=.o)
TEST_SRC = s21_test_matrix.c
LIB = s21_matrix.a

.PHONY: all clean test s21_matrix.a gcov_report clang

all: s21_matrix.a

s21_matrix.a: $(OBJ)
	ar rcs $(LIB) $(OBJ)
	ranlib $(LIB)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

test: clean_gcov $(LIB)
	$(CC) $(CFLAGS) $(GCOV_FLAGS) $(SRC) $(TEST_SRC) -o s21_test $(LDFLAGS) $(CHECK_FLAGS)
	./s21_test

valgrind: clean $(LIB)
	$(CC) $(CFLAGS) $(SRC) $(TEST_SRC) -o s21_test $(LDFLAGS) $(CHECK_FLAGS)
	valgrind $(VALGRIND_FLAGS) ./s21_test

fsanitize: clean $(LIB)
	$(CC) $(CFLAGS) $(FSANITIZE_FLAGS) $(SRC) $(TEST_SRC) -o s21_test_san $(LDFLAGS) $(CHECK_FLAGS)
	./s21_test_san

gcov_report: clean_gcov
	$(CC) $(CFLAGS) $(GCOV_FLAGS) $(SRC) $(TEST_SRC) -o s21_test_gcov $(LDFLAGS) $(CHECK_FLAGS)
	./s21_test_gcov
	lcov --capture --directory . --output-file coverage.info $(LCOV_IGNORE_ERRORS)
	lcov --remove coverage.info '/usr/*' --output-file coverage.info $(LCOV_IGNORE_ERRORS)
	genhtml coverage.info --output-directory gcov_report
	@echo "Report generated in gcov_report/index.html"

clean_gcov:
	rm -f *.gcda *.gcno *.gcov coverage.info
	rm -rf gcov_report

clean: clean_gcov
	rm -f $(OBJ) $(LIB) s21_test s21_test_gcov s21_test_san *.o

clang:
	clang-format -i --style="{BasedOnStyle: Google}" *.c *.h