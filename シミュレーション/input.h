/* input.h - auto-generated from input.c */
/* Do not edit manually */

#ifndef INPUT_H
#define INPUT_H

/* Constants */
#define N_FOOD        50
#define FOOD_RADIUS   1.0
#define ENERGY_INIT   100.0
#define ENERGY_FOOD   10.0

/* Global variables */
extern double energy;

/* Function declarations */
void init_food(void);
void init_energy(void);
double wrap(double val);
int update_energy(double x, double y, int moved);
void get_inputs(double x, double y, double theta, double *inputs);

#endif /* INPUT_H */
