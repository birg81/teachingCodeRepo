CC = gcc
CFLAGS = -std=c99 -Wall -pedantic
TARGET = main
OBJS = main.o PointsLib.o

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

%.o: %.c PointsLib.h
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: clean
