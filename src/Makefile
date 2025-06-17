# Задаем переменные
LIB = s21_decimal.a
TEST_RULES = test.check
TEST_FILE = test.c
TEST_EXE = test
GCOV_DIR = gcov_report
GCOV_EXE = $(GCOV_DIR)/$(TEST_EXE)

# Компилятор
CC = gcc

# Флаги
CFLAGS = -std=c11 -Wall -Wextra -Werror -pedantic
TFLAGS = -lcheck -lm -lsubunit -pthread -lrt
GCOV_FLAGS = --coverage

# Находим файлы для сборки библиотеки
FUNCTIONS = $(wildcard s21*.c)

# Создаем список объектных файлов
OBJS = $(FUNCTIONS:.c=.o)

# Главная цель
all: $(LIB)	

# Компиляция файлов функций
%.o: %.c
	@$(CC) $(CFLAGS) -c $< -o $@	

# Сборка библиотеки
$(LIB): $(OBJS)
	@ar rcs $@ $^	
	@rm -f *.o
	@cp ../materials/linters/.clang-format ./
	@clang-format -i *.c *.h
	@rm -f .clang-format

# Генерация тестового файла
$(TEST_FILE): $(TEST_RULES)
	@checkmk clean_mode=1 $(TEST_RULES) > $(TEST_FILE)

# Сборка тестов
build_test: $(LIB) $(TEST_FILE) $(TEST_RULES)
	@$(CC) $(CFLAGS) $(TEST_FILE) $(LIB) $(TFLAGS) -o $(TEST_EXE)

# Запуск тестов
test: build_test
	@./$(TEST_EXE)

# Тест на работу с памятью
valgrind: build_test
	@valgrind --tool=memcheck --leak-check=full --log-file=valgrind.txt --trace-children=no ./$(TEST_EXE)
	@echo "Valgrind summary:"
	@grep "ERROR SUMMARY" valgrind.txt | tail -n 1

cpp:
	cppcheck --enable=all --inconclusive --std=c11 --suppress=unusedFunction --suppress=missingIncludeSystem --force s21*.c

# Отчет о покрытии кода
gcov_report: $(TEST_FILE)
	@mkdir -p $(GCOV_DIR)
	@$(CC) $(GCOV_FLAGS) $(CFLAGS) $(TEST_FILE) $(FUNCTIONS) $(TFLAGS) -o $(GCOV_EXE)
	@cd $(GCOV_DIR) && ./$(TEST_EXE)
	@lcov --capture --directory $(GCOV_DIR) --output-file $(GCOV_DIR)/coverage.info
	@genhtml $(GCOV_DIR)/coverage.info --output-directory $(GCOV_DIR)/coverage_report
	@echo "Coverage report generated in $(GCOV_DIR)/coverage_report"

print-functions:
	@echo $(FUNCTIONS)

# Очистка
clean:
	@rm -f *.o
	@rm -f $(TEST_FILE) $(TEST_EXE) $(LIB)
	@rm -rf $(GCOV_DIR)
	@rm -f *.txt
	@find . -maxdepth 1 -type f ! -name '*.*' ! -name 'Makefile' -exec rm -f {} +

.PHONY: all test build_test valgrind gcov_report clean
