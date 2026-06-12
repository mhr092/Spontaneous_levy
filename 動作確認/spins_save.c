/* spins_save.c

brain.hの関数を実行してspinsをcsvに保存

 * Initialize Ising NN, run simulation, save J.csv and spins.csv
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "brain.h"

#define N_STEPS 500

/* Save spin state as one CSV row */
void save_spins_csv(FILE *fp, int step) {
    fprintf(fp, "%d", step);
    for (int i = 0; i < N_TOTAL; i++)
        fprintf(fp, ",%d", spin[i]);
    fprintf(fp, "\n");
}

/* Save coupling matrix to CSV (non-zero only) */
void save_J_csv(FILE *fp) {
    fprintf(fp, "i,j,J\n");
    for (int i = 0; i < N_TOTAL; i++)
        for (int j = i + 1; j < N_TOTAL; j++)
            if (J[i][j] != 0.0)
                fprintf(fp, "%d,%d,%.6f\n", i, j, J[i][j]);
}

int main(void) {
    srand((unsigned)time(NULL));

    init_weights();
    init_spins();

    FILE *fp_spin = fopen("spins.csv", "w");
    FILE *fp_J    = fopen("J.csv", "w");
    if (!fp_spin || !fp_J) {
        fprintf(stderr, "Could not open output files\n");
        return 1;
    }

    /* header */
    fprintf(fp_spin, "step");
    for (int i = 0; i < N_TOTAL; i++)
        fprintf(fp_spin, ",s%d", i);
    fprintf(fp_spin, "\n");

    save_spins_csv(fp_spin, 0);

    for (int step = 1; step <= N_STEPS; step++) {
        metropolis_sweep();
        save_spins_csv(fp_spin, step);
    }

    save_J_csv(fp_J);

    fclose(fp_spin);
    fclose(fp_J);

    printf("Saved spins.csv (%d steps) and J.csv\n", N_STEPS);
    printf("Neuron indices: input=0-%d, hidden=%d-%d, output=%d-%d\n",
           N_INPUT-1, N_INPUT, N_INPUT+N_HIDDEN-1,
           N_INPUT+N_HIDDEN, N_TOTAL-1);

    return 0;
}