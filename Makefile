IDIR =./include
CC=gcc
CFLAGS=-I$(IDIR)-ffast-math -lm

ODIR=./

LIBS=

_OBJ = main.o filters.o ringbuffer.o
OBJ = $(patsubst %,$(ODIR)/%,$(_OBJ))

$(ODIR)/%.o: %.c
	$(CC) -c -o $@ $< $(CFLAGS)

main: $(OBJ)
	$(CC) -o $@ $^ $(CFLAGS) $(LIBS)

.PHONY: clean

clean:
	rm -f $(ODIR)/*.o

