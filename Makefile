CC = gcc
CFLAGS = -Wall -pthread

all: bridge_sim

bridge_sim: main.o bridge.o student.o
	$(CC) $(CFLAGS) -o bridge_sim main.o bridge.o student.o

main.o: main.c bridge.h student.h
	$(CC) $(CFLAGS) -c main.c

bridge.o: bridge.c bridge.h student.h
	$(CC) $(CFLAGS) -c bridge.c

student.o: student.c student.h
	$(CC) $(CFLAGS) -c student.c

clean:
	rm -f *.o bridge_sim