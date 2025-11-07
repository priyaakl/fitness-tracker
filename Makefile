CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -O2

SRCS = main.c activity.c storage.c suggest.c
OBJS = $(SRCS:.c=.o)
TARGET = tracker

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET) activities.csv

.PHONY: all clean