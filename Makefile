# Libraries for Julia Embedding
JULIA_DIR := $(shell julia -e 'print(joinpath(Sys.BINDIR, ".."))')
JULIA_LIB = -L$(JULIA_DIR)/lib -Wl,-rpath,$(JULIA_DIR)/lib
JULIA_INC = -I$(JULIA_DIR)/include/julia
JULIA_FLAGS = -ljulia $(JULIA_LIB) $(JULIA_INC)

LIB = ./lib/ringbuffer
LIB += ./lib/bessel-library/include

IDIR = ./include $(LIB)

CC = gcc

ODIR = ./

LIB_SRC := $(shell find $(LIB) -name '*.c' ! -name 'main.c')
LIB_OBJ := $(patsubst %.c, %.o, $(LIB_SRC))

SRC := $(shell find ./src -name '*.c')
SRC_OBJ := $(patsubst %.c, %.o, $(SRC))

_OBJ = main.o $(SRC_OBJ)
_OBJ += $(LIB_OBJ)
OBJ = $(patsubst %,$(ODIR)%,$(_OBJ))

CFLAGS = $(addprefix -I,$(IDIR)) $(addprefix -I,$(LIB))
CFLAGS += -ffast-math -lm

_TEST_OBJ = tests/main.o tests/tests.o $(SRC_OBJ)
_TEST_OBJ += $(LIB_OBJ)
TEST_OBJ = $(patsubst %,$(ODIR)%,$(_TEST_OBJ))

$(ODIR)/%.o: %.c
	$(CC) -c -o $@ $< $(CFLAGS) $(JULIA_FLAGS)

main: $(OBJ)
	$(CC) -o $@ $^ $(CFLAGS)

tests: $(TEST_OBJ)
	$(CC) -o run_tests $^ $(CFLAGS) $(JULIA_FLAGS)

print:
	echo $(JULIA_FLAGS)
.PHONY: clean

clean:
	rm -f $(ODIR)/*.o
	rm -f main
	rm -f run_tests
	rm -f $(LIB_OBJ)
	rm -f $(SRC_OBJ)
