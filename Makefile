# Libraries for Julia Embedding
JULIA_DIR := $(shell julia -e 'print(joinpath(Sys.BINDIR, ".."))')
JULIA_LIB = -L$(JULIA_DIR)/lib -Wl,-rpath,$(JULIA_DIR)/lib
JULIA_INC = -I$(JULIA_DIR)/include/julia
JULIA_FLAGS = -ljulia $(JULIA_LIB) $(JULIA_INC)

IDIR = ./include ./libs

CC = gcc

TEST_FLAGS = $(CFLAGS) $(JULIA_FLAGS)

ODIR = ./

LIBS = ./libs
LIBS_SRC := $(shell find $(LIBS) -name '*.c' ! -name 'main.c')
LIBS_OBJ := $(patsubst %.c, %.o, $(LIBS_SRC))

_OBJ = main.o filters.o
_OBJ += $(LIBS_OBJ)
OBJ = $(patsubst %,$(ODIR)%,$(_OBJ))

CFLAGS = $(addprefix -I,$(IDIR)) $(addprefix -L,$(LIBS))
CFLAGS += -ffast-math -lm
CFLAGS += $(JULIA_FLAGS)

$(ODIR)/%.o: %.c
	$(CC) -c -o $@ $< $(CFLAGS)

main: $(OBJ)
	$(CC) -o $@ $^ $(CFLAGS)

print:
	echo $(CC) -o $@ $^ $(CFLAGS) $(LIBS)
	echo $(IDIR)

.PHONY: clean

clean:
	rm -f $(ODIR)/*.o
