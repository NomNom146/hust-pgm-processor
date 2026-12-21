CC = gcc
CFLAGS = -Wall -Wextra -g -Iinclude
LDLIBS = -lm
SRCS = src/main.c src/memory.c src/io.c src/transform.c

ifeq ($(OS),Windows_NT)
TARGET = pgm_tool.exe
CLEAN_CMD = @if exist $(TARGET) del /Q /F $(TARGET)
else
TARGET = pgm_tool
CLEAN_CMD = rm -f $(TARGET)
endif

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SRCS) include/pgm.h include/transform.h
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET) $(LDLIBS)

clean:
	$(CLEAN_CMD)
