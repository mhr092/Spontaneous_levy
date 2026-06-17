/* test_sim.c
 * Behavioral simulation using Ising NN brain + environment
 * Usage: ./test_sim <offset>
 * Output: trajectory.csv
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include "brain.h"
#include "step.h"
#include "input.h"

#define N_STEPS 1000

int ENV_SIZE = N_STEPS;

double read_Tc(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) { fprintf(stderr, "Could not open %s\n", filename); exit(1); }
    char buf[64];
    if (fgets(buf, sizeof(buf), fp) == NULL) { fprintf(stderr, "Failed to read header\n"); exit(1); }
    double t, C, X;
    double T_c_C = -1.0, T_c_X = -1.0, C_max = -1.0, X_max = -1.0;
    while (fscanf(fp, "%lf,%lf,%lf", &t, &C, &X) == 3) {
        if (C > C_max) { C_max = C; T_c_C = t; }
        if (X > X_max) { X_max = X; T_c_X = t; }
    }
    fclose(fp);
    return (T_c_C + T_c_X) / 2.0;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <offset>\n", argv[0]);
        return 1;
    }

    double offset = atof(argv[1]);
    srand((unsigned)time(NULL));

    load_J("J.csv");
    double T_c = read_Tc("heat_mag.csv");
    T = T_c + offset;
    printf("T_c = %.3f, offset = %.3f, T = %.3f\n", T_c, offset, T);

    init_spins();
    clear_input();
    init_food();
    init_energy();

    double x     = ENV_SIZE / 2.0;
    double y     = ENV_SIZE / 2.0;
    double theta = 0.0;

    FILE *fp = fopen("trajectory.csv", "w");
    if (!fp) { fprintf(stderr, "Could not open trajectory.csv\n"); return 1; }
    fprintf(fp, "step,x,y,theta,energy,spin_L,spin_R\n");
    fprintf(fp, "0,%.4f,%.4f,%.4f,%.4f,%d,%d\n",
            x, y, theta, energy, spin[IDX_L], spin[IDX_R]);

    double energy_sum = energy;
    int alive = 1;

    for (int step = 1; step <= N_STEPS && alive; step++) {
        /* get sensor inputs */
        double inputs[4];
        get_inputs(x, y, theta, inputs);

        /* move (set_input called inside each sweep) */
        int moved = move_agent(&x, &y, &theta, inputs);

        /* toroidal wrap */
        x = wrap(x);
        y = wrap(y);

        /* update energy */
        alive = update_energy(x, y, moved);
        energy_sum += energy;

        fprintf(fp, "%d,%.4f,%.4f,%.4f,%.4f,%d,%d\n",
                step, x, y, theta, energy, spin[IDX_L], spin[IDX_R]);
    }

    fclose(fp);

    double fitness = energy_sum / N_STEPS;
    printf("Fitness (avg energy) = %.4f\n", fitness);
    printf("Saved trajectory.csv\n");

    return 0;
}