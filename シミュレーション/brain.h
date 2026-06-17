/* brain.h - auto-generated from brain.c */
/* Do not edit manually */

#ifndef BRAIN_H
#define BRAIN_H

/* Constants */
#define N_INPUT  4
#define N_HIDDEN 4
#define N_OUTPUT 2
#define N_TOTAL  (N_INPUT + N_HIDDEN + N_OUTPUT)
#define IDX_L  (N_INPUT + N_HIDDEN)
#define IDX_R  (N_INPUT + N_HIDDEN + 1)
#define N_MC_PER_STEP 10

/* Global variables */
extern double J[N_TOTAL][N_TOTAL];
extern int    spin[N_TOTAL];
extern double T;
extern double H[N_TOTAL];

/* Function declarations */
double rand_double(void);
int is_connected(int i, int j);
void init_weights(void);
void load_J(const char *filename);
void init_spins(void);
void clear_input(void);
void set_input(double *inputs);
double local_field(int i);
void metropolis_step(int i);
void metropolis_sweep(void);

#endif /* BRAIN_H */
