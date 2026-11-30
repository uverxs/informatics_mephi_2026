CC = gcc
CFLAGS = -g
TARGET = lab
SRCS = main.c stack.c sort.c

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET)
