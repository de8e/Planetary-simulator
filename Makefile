SRCS= loader_planet.c HUD.c planet_simulation.c general_functions.c collision_functions.c motion_trajectory_functions.c graphic_functions.c utility_functions.c
OBJS=$(SRCS:.c=.o)
EXES=$(SRCS:.c=.x)

CC=gcc
CFLAGS=-Wall -Werror -MMD -MP
LDFLAGS=-lraylib -lm -lGL -lpthread -ldl -lrt -lX11

.PHONY: all run clean realclean run100 runsolar run_custom

all: planet_simulation.x

profile: CFLAGS += -pg
profile: LDFLAGS += -pg
profile: planet_simulation.x
	./planet_simulation.x 100bodies.txt planets.txt
	gprof planet_simulation.x gmon.out > profile_report.txt
	@echo "Profile saved to profile_report.txt"
	@rm -f *.o *.d gmon.out planet_simulation.x

planet_simulation.x: $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)
	@rm -f *.o *.d

run: planet_simulation.x
	./planet_simulation.x planets.txt 

runsolar: planet_simulation.x
	./planet_simulation.x planets.txt
	@rm -f planet_simulation.x

run100: planet_simulation.x
	./planet_simulation.x 100bodies.txt 
	@rm -f planet_simulation.x

#make run FILE=planets2.txt
run_custom: planet_simulation.x
	./planet_simulation.x $(FILE) 
	@rm -f planet_simulation.x

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

-include $(OBJS:.o=.d)

clean:
	@rm -f *~ *.o *.d

realclean: clean
	@rm -f *.x *.d