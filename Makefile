FILES=Planet.c

EXE=$(patsubst %.c,%.x, $(FILES))

CC=gcc
CFLAGS=-Wall -Werror
LDFLAGS= 

all: $(EXE)

%.x: %.c
	$(CC) $(CFLAGS) $< -o $@ $(LDFLAGS)


clean:
	@rm -f *~
	@rm -f *.o
	@rm -f tests/*~

realclean: clean
	@rm -f $(EXE)
