/* brain.c

共通関数のみ

 * Ising NN: common functions (no main)
 * - weight initialization
 * - spin initialization
 * - Metropolis update
 * - load J from CSV
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/* Number of neurons */
#define N_INPUT  4
#define N_HIDDEN 4
#define N_OUTPUT 2
#define N_TOTAL  (N_INPUT + N_HIDDEN + N_OUTPUT)

/* Output neuron indices */
#define IDX_L  (N_INPUT + N_HIDDEN)
#define IDX_R  (N_INPUT + N_HIDDEN + 1)

/* Simulation settings */
#define N_MC_PER_STEP 10


/* Global variables */
double J[N_TOTAL][N_TOTAL];
int    spin[N_TOTAL];
double T = 1.0;
double H[N_TOTAL]; /* external field */

/* Random number [0,1) */
double rand_double(void) {
    return (double)rand() / ((double)RAND_MAX + 1.0);
}

/* Check if neurons i and j are connected */
int is_connected(int i, int j) {
    if (i == j) return 0;

    int i_in  = (i < N_INPUT);
    int i_hid = (i >= N_INPUT && i < N_INPUT + N_HIDDEN);
    int i_out = (i >= N_INPUT + N_HIDDEN);

    int j_in  = (j < N_INPUT);
    int j_hid = (j >= N_INPUT && j < N_INPUT + N_HIDDEN);
    int j_out = (j >= N_INPUT + N_HIDDEN);

    if ((i_in  && j_hid) || (i_hid && j_in))  return 1; /* input-hidden */
    if ((i_hid && j_out) || (i_out && j_hid))  return 1; /* hidden-output */
    if (i_hid && j_hid)                         return 1; /* hidden内 */

    return 0;
}

/* Initialize weights (symmetric, random [-1,+1]) */
void init_weights(void) {
    for (int i = 0; i < N_TOTAL; i++)
        for (int j = 0; j < N_TOTAL; j++)
            J[i][j] = 0.0;

    for (int i = 0; i < N_TOTAL; i++) {
        for (int j = i + 1; j < N_TOTAL; j++) {
            if (is_connected(i, j)) {
                double w = rand_double() * 2.0 - 1.0;
                J[i][j] = w;
                J[j][i] = w;
            }
        }
    }
}

/* Load coupling matrix from CSV */
void load_J(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        fprintf(stderr, "Could not open %s\n", filename);
        exit(1);
    }
    for (int i = 0; i < N_TOTAL; i++)
        for (int j = 0; j < N_TOTAL; j++)
            J[i][j] = 0.0;

    char buf[64];
    if (fgets(buf, sizeof(buf), fp) == NULL) {
        fprintf(stderr, "Failed to read header\n");
        exit(1);
    }
    int i, j;
    double w;
    while (fscanf(fp, "%d,%d,%lf", &i, &j, &w) == 3) {
        J[i][j] = w;
        J[j][i] = w;
    }
    fclose(fp);
}

/* Initialize spins (random ±1) */
void init_spins(void) {
    for (int i = 0; i < N_TOTAL; i++)
        spin[i] = (rand_double() < 0.5) ? +1 : -1;
}

/* Clear external field (spontaneous dynamics) */
void clear_input(void) {
    for (int i = 0; i < N_TOTAL; i++)
        H[i] = 0.0;
}
 
/* Set external field for input neurons from sensor values [-1,+1] */
void set_input(double *inputs) {
    clear_input();
    for (int i = 0; i < N_INPUT-1; i++)
        H[i] = inputs[i];
}

/* Local field of neuron i */
double local_field(int i) {
    double h = H[i];
    for (int j = 0; j < N_TOTAL; j++)
        h += J[i][j] * spin[j];
    return h;
}

/* Metropolis update for neuron i */
void metropolis_step(int i) {
    double h  = local_field(i);
    double dE = 2.0 * spin[i] * h;
    if (dE < 0.0 || rand_double() < exp(-dE / T))
        spin[i] = -spin[i];
}

/* One Monte Carlo sweep (N_TOTAL random updates) */
void metropolis_sweep(void) {
    for (int i = 0; i < N_TOTAL; i++)
        metropolis_step(rand() % N_TOTAL);
}


