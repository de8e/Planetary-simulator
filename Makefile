# Project files
SRCS=planet_simulation.c general_functions.c collision_functions.c motion_trajectory_functions.c graphic_functions.c test_distance.c
OBJS=$(SRCS:.c=.o)
EXES=$(SRCS:.c=.x)

CC=gcc
CFLAGS=-Wall -Werror -MMD -MP
LDFLAGS=-lraylib -lm

.PHONY: all run test clean realclean

# Main executable (planet simulation)
all: planet_simulation.x

planet_simulation.x: planet_simulation.o general_functions.o collision_functions.o motion_trajectory_functions.o graphic_functions.o
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)
	@rm -f *.o *.d

# Test executable
test_distance.x: test_distance.o general_functions.o
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)
	@rm -f *.o *.d

# Pattern rule for object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Include dependency files if they exist
-include $(OBJS:.o=.d)

run: planet_simulation.x
	./planet_simulation.x

test: test_distance.x
	./test_distance.x

clean:
	@rm -f *~ *.o *.d

realclean: clean
	@rm -f *.x
