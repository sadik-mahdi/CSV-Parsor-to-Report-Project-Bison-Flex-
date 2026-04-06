# ─────────────────────────────────────────────────────────────
# Makefile - Student CSV Parser
# Requires: flex, bison, gcc, make
# ─────────────────────────────────────────────────────────────

CC     = gcc
CFLAGS = -Wall -Wextra -g

TARGET = csvparser
SRCS   = parser.tab.c lex.yy.c student.c main.c

all: $(TARGET)

# Step 1: Bison generates parser.tab.c + parser.tab.h from grammar
parser.tab.c parser.tab.h: parser.y
	bison -d parser.y

# Step 2: Flex generates lex.yy.c from lexer rules
lex.yy.c: lexer.l parser.tab.h
	flex lexer.l

# Step 3: Compile everything into the binary
$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS) -lfl

# ── Convenience targets ───────────────────────────────────────

run: $(TARGET)
	./$(TARGET) data/students.csv

summary: $(TARGET)
	./$(TARGET) data/students.csv --summary

all-report: $(TARGET)
	./$(TARGET) data/students.csv --all

grade-a: $(TARGET)
	./$(TARGET) data/students.csv --grade A

test: $(TARGET)
	@echo "=== Test 1: Show All ==="
	./$(TARGET) data/students.csv --all
	@echo ""
	@echo "=== Test 2: Grade A Filter ==="
	./$(TARGET) data/students.csv --grade A
	@echo ""
	@echo "=== Test 3: Error Handling ==="
	./$(TARGET) data/students_errors.csv --all

clean:
	rm -f $(TARGET) parser.tab.c parser.tab.h lex.yy.c *.o

.PHONY: all run summary all-report grade-a test clean
