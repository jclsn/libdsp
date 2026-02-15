JULIA_DIR := $(shell julia -e 'print(joinpath(Sys.BINDIR, ".."))')
JULIA_FLAGS = -I$(JULIA_DIR)/include/julia -L$(JULIA_DIR)/lib -Wl,-rpath,$(JULIA_DIR)/lib -ljulia

IDIR = ./include

CC = gcc
CFLAGS = -I$(IDIR)-ffast-math -lm $(JULIA_FLAGS)

ODIR = ./

LIBS =

_OBJ = main.o filters.o ringbuffer/ringbuffer.o
OBJ = $(patsubst %,$(ODIR)/%,$(_OBJ))

$(ODIR)/%.o: %.c
	$(CC) -c -o $@ $< $(CFLAGS)

main: $(OBJ)
	$(CC) -o $@ $^ $(CFLAGS) $(LIBS)

.PHONY: clean

clean:
	rm -f $(ODIR)/*.o
