include ../Makefile.common

FILES=Planet.c

EXE=$(patsubst %.c,%.x, $(FILES))

CC=gcc
CFLAGS=-Wall -Werror -I$(INC)
LDFLAGS=-L$(LIB) 

all: $(EXE)

%.x: %.c
	$(CC) $(CFLAGS) $< -o $@ $(LDFLAGS)


clean:
	@rm -f *~
	@rm -f *.o
	@rm -f tests/*~

realclean: clean
	@rm -f $(EXE)
