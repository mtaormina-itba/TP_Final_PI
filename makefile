CC = gcc
CFLAGS = -pedantic -std=c23 -Wall -Wextra -fsanitize=address -g -I backend -I frontend -I frontend/CTABLE

BACKEND = backend/stationsADT.c

CTABLE = frontend/CTABLE/htmlTable.o

COMMON = frontend/main.c frontend/csvUtils.c

all: trainsCH trainsBE

trainsCH: $(COMMON) frontend/readerCH.c $(BACKEND) $(CTABLE) backend/*.h frontend/*.h
	$(CC) $(CFLAGS) -D CH $(COMMON) frontend/readerCH.c $(BACKEND) $(CTABLE) -o $@

trainsBE: $(COMMON) frontend/readerBE.c $(BACKEND) $(CTABLE) backend/*.h frontend/*.h
	$(CC) $(CFLAGS) -D BE $(COMMON) frontend/readerBE.c $(BACKEND) $(CTABLE) -o $@

# CTable es de la catedra, no podemos modificar, asumimos que no deberia fallar al ser dado por la catedra
# pero por el enunciado no deben haber warnings, este warning es el unico ignorado
$(CTABLE): frontend/CTABLE/htmlTable.c frontend/CTABLE/htmlTable.h
	$(CC) $(CFLAGS) -Wno-sign-compare -c frontend/CTABLE/htmlTable.c -o $@

clean:
	rm -f trainsCH trainsBE $(CTABLE) query*.csv query*.html

.PHONY: all clean