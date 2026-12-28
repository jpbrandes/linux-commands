# Compiler and flags (includes -g for GDB debugging and warning flags)
CC = gcc
CFLAGS = -Wall -Wextra -g

# Study directories
DIRS = cp cd date echo grep \
       ls mkdir mv pwd rmdir touch 

# Find all .c source files inside the listed directories
SRCS = $(foreach dir, $(DIRS), $(wildcard $(dir)/*.c))

# Generate target executable paths with .exe extension
TARGETS = $(SRCS:.c=.exe)

# Detect OS to set the proper clean command
ifeq ($(OS),Windows_NT)
	RM_CMD = del /s /q *.exe
else
	RM_CMD = rm -f $(TARGETS)
endif

# Default rule: 'make' compiles all exercises in the repository
all: $(TARGETS)

# Pattern rule: compiles any .c file into its corresponding .exe executable
%.exe: %.c
	$(CC) $(CFLAGS) $< -o $@

# 'make clean' removes all generated .exe files across all directories
clean:
	$(RM_CMD)

.PHONY: all clean
