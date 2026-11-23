CC = gcc
CFLAGS = -Wall -Wextra -g -Iinclude
SRCS = src/main.c src/memory.c src/io.c src/transform.c

ifeq ($(OS),Windows_NT)
	TARGET = pgm_tool.exe
	RM = del /Q /F
else
	TARGET = pgm_tool
	RM = rm -f
endif

all: $(TARGET)

$(TARGET): $(SRCS)
$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

clean:
$(RM) $(TARGET)