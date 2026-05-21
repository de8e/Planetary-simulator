
SRCS= loader_planet.c HUD.c planet_simulation.c general_functions.c collision_functions.c motion_trajectory_functions.c graphic_functions.c 
OBJS=$(SRCS:.c=.o)
EXES=$(SRCS:.c=.x)

CC=gcc
CFLAGS=-Wall -Werror -MMD -MP
LDFLAGS=-lraylib -lm -lGL -lpthread -ldl -lrt -lX11

.PHONY: all run test clean realclean


all: planet_simulation.x

planet_simulation.x: loader_planet.o HUD.o planet_simulation.o general_functions.o collision_functions.o motion_trajectory_functions.o graphic_functions.o utility_functions.o
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)
	@rm -f *.o *.d


test_distance.x: general_functions.o
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)
	@rm -f *.o *.d


%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@


-include $(OBJS:.o=.d)

run: planet_simulation.x
	./planet_simulation.x

test: test_distance.x
	./test_distance.x

clean:
	@rm -f *~ *.o *.d

realclean: clean
	@rm -f *.x *.d 
