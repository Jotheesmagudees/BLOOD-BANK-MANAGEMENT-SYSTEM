CC = gcc
CFLAGS = -std=c11 -Wall -Wextra
TARGET = bloodbank
SRCS = main.c blood_bank.c

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f $(TARGET) donors.bin

.PHONY: all clean
