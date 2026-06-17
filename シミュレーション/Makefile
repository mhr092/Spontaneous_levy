CC     = gcc
CFLAGS = -O2 -Wall
LIBS   = -lm

all: main_move

main_move: brain.c step.c input.c main_move.c brain.h step.h input.h
	$(CC) $(CFLAGS) brain.c step.c input.c main_move.c -o main_move $(LIBS)

# ヘッダ自動生成
brain.h: brain.c
	python h_generator.py brain.c

step.h: step.c
	python h_generator.py step.c

input.h: input.c
	python h_generator.py input.c

run: J.csv heat_mag.csv
	./main_move 0.0

clean:
	rm -f main_move *.csv *.gif *.pdf

.PHONY: all run clean