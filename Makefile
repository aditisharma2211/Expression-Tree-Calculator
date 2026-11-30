CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic
TARGET = expression_calculator
SOURCES = module1_tree/expression_tree.c module2_calculator/evaluator.c module2_calculator/main.c

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe

.PHONY: all run clean
