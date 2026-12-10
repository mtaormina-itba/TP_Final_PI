CC = gcc
CFLAGS = -pedantic -std=c23 -Wall -Wextra -fsanitize=address -g -I backend -I frontend -I frontend/CTABLE

BACKEND = backend/stationsADT.c

CTABLE = frontend/CTABLE/htmlTable.c

COMMON = frontend/main.c frontend/csvUtils.c

all: trainsCH trainsBE

trainsCH: $(COMMON) frontend/readerCH.c $(BACKEND) $(CTABLE) backend/*.h frontend/*.h
	$(CC) $(CFLAGS) -D CH $(COMMON) frontend/readerCH.c $(BACKEND) $(CTABLE) -o $@

trainsBE: $(COMMON) frontend/readerBE.c $(BACKEND) $(CTABLE) backend/*.h frontend/*.h
	$(CC) $(CFLAGS) -D BE $(COMMON) frontend/readerBE.c $(BACKEND) $(CTABLE) -o $@

clean:
	rm -f trainsCH trainsBE query*.csv query*.html

.PHONY: all clean