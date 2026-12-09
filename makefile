CC = gcc
CFLAGS = -pedantic -std=c23 -Wall -Wextra -fsanitize=address -g -Ibackend -Ifrontend -Ifrontend/CTABLE

BACKEND = backend/trainDelaysADT.c

CTABLE = frontend/CTABLE/htmlTable.c

all: trainsCH trainsBE

trainsCH: frontend/main.c frontend/readerCH.c $(BACKEND) $(CTABLE) backend/*.h frontend/*.h
	$(CC) $(CFLAGS) -DCH frontend/main.c frontend/readerCH.c $(BACKEND) $(CTABLE) -o $@

trainsBE: frontend/main.c frontend/readerBE.c $(BACKEND) $(CTABLE) backend/*.h frontend/*.h
	$(CC) $(CFLAGS) -DBE frontend/main.c frontend/readerBE.c $(BACKEND) $(CTABLE) -o $@

clean:
	rm -f trainsCH trainsBE

.PHONY: all clean