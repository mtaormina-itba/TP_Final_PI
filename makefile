CC = gcc
CFLAGS = -pedantic -std=c23 -Wall -Wextra -fsanitize=address -g -Ibackend -Ifrontend

BACKEND = backend/trainDelaysADT.c

all: trainsCH trainsBE

trainsCH: frontend/main.c frontend/readerCH.c $(BACKEND) backend/*.h frontend/*.h
	$(CC) $(CFLAGS) -DCH frontend/main.c frontend/readerCH.c $(BACKEND) -o $@

trainsBE: frontend/main.c frontend/readerBE.c $(BACKEND) backend/*.h frontend/*.h
	$(CC) $(CFLAGS) -DBE frontend/main.c frontend/readerBE.c $(BACKEND) -o $@

clean:
	rm -f trainsCH trainsBE

.PHONY: all clean