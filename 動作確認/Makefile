CC     = gcc
CFLAGS = -O2 -Wall
LIBS   = -lm

all: spins_save heat_mag

spins_save: brain.c spins_save.c brain.h
	$(CC) $(CFLAGS) brain.c spins_save.c -o spins_save $(LIBS)

heat_mag: brain.c heat_mag.c brain.h
	$(CC) $(CFLAGS) brain.c heat_mag.c -o heat_mag $(LIBS)

run: heat_mag.csv brain_anim

J.csv spins.csv: spins_save
	./spins_save

heat_mag.csv: heat_mag J.csv
	./heat_mag

heat_mag_plot: heat_mag.csv
	python heat_mag_plot.py heat_mag.csv

brain_anim: spins.csv
	python animation_brain.py spins.csv

clean:
	rm -f spins_save heat_mag *.csv *.gif

.PHONY: all run clean brain_anim