# Libraries for Julia Embedding
JULIA_DIR := $(shell julia -e 'print(joinpath(Sys.BINDIR, ".."))')
JULIA_LIB = -L$(JULIA_DIR)/lib -Wl,-rpath,$(JULIA_DIR)/lib
JULIA_INC = -I$(JULIA_DIR)/include/julia
JULIA_FLAGS = -ljulia $(JULIA_LIB) $(JULIA_INC)

IDIR = ./include ./libs

CC = gcc

ODIR = ./

LIBS = ./libs
LIBS_SRC := $(shell find $(LIBS) -name '*.c' ! -name 'main.c')
LIBS_OBJ := $(patsubst %.c, %.o, $(LIBS_SRC))

_OBJ = main.o filters.o
_OBJ += $(LIBS_OBJ)
OBJ = $(patsubst %,$(ODIR)%,$(_OBJ))

CFLAGS = $(addprefix -I,$(IDIR)) $(addprefix -L,$(LIBS))
CFLAGS += -ffast-math -lm

_TEST_OBJ = tests/main.o tests/tests.o filters.o
_TEST_OBJ += $(LIBS_OBJ)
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
