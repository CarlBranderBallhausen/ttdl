CC = clang
CFLAGS = -Wall -Wextra
TARGET = main
SRCS = $(wildcard *.c)

.PHONY: all test clean

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

test: $(TARGET)
	@echo "\n"
	@./$(TARGET)
	@rm -f $(TARGET)

clean:
	rm -f $(TARGET)