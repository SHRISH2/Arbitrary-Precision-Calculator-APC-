# Define the compiler
CC := gcc

# Compilation flags (-g for debugging, -Wall for all warnings)
CFLAGS := -Wall -g

# The name of your final executable
TARGET := a.out

# List all your source files (.c files)
SRCS := convert.c \
        insert_first.c \
        insert_last.c \
        main.c \
        operation.c \
        print.c \
        validate.c

# Automatically create a list of object files (.o) from the source files
OBJS := $(SRCS:.c=.o)

# The first rule is the default rule (executed when you just type 'make')
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

# Rule to compile .c files into .o files
%.o: %.c headers.h
	$(CC) $(CFLAGS) -c $< -o $@

# Rule to clean up the directory (removes .o files and the executable)
clean:
	rm -rf $(OBJS) $(TARGET)

# Useful for re-compiling everything from scratch
re: clean $(TARGET)