/* heat_mag.c
 * Scan temperature T, measure specific heat C and susceptibility X
 * Uses brain.c for NN functions
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include "brain.h"

/* Temperature scan settings */
#define T_MIN   0.1
#define T_MAX   3.0
#define T_STEP  0.1
#define T_STEPS ((int)((T_MAX - T_MIN) / T_STEP) + 1)

/* Sampling steps */
#define N_WARMUP 1000
#define N_SAMPLE 5000

/* Total energy */
double calc_energy(void) {
    double E = 0.0;
    for (int i = 0; i < N_TOTAL; i++)
        for (int j = i + 1; j < N_TOTAL; j++)
            E -= J[i][j] * spin[i] * spin[j];
    return E;
}

/* Magnetization (mean spin) */
double calc_magnetization(void) {
    double M = 0.0;
    for (int i = 0; i < N_TOTAL; i++)
        M += spin[i];
    return M / N_TOTAL;
}

/* Measure specific heat C and susceptibility X at temperature T */
void measure(double *C_out, double *X_out) {
    double E_sum = 0.0, E2_sum = 0.0;
    double M_sum = 0.0, M2_sum = 0.0;

    for (int s = 0; s < N_WARMUP; s++)
        metropolis_sweep();

    for (int s = 0; s < N_SAMPLE; s++) {
        metropolis_sweep();
        double E = calc_energy();
        double M = calc_magnetization();
        E_sum  += E;
        E2_sum += E * E;
        M_sum  += fabs(M);
        M2_sum += M * M;
    }

    double E_mean  = E_sum  / N_SAMPLE;
    double E2_mean = E2_sum / N_SAMPLE;
    double M_mean  = M_sum  / N_SAMPLE;
    double M2_mean = M2_sum / N_SAMPLE;

    /* specific heat: C = (<E^2> - <E>^2) / (N * T^2) */
    *C_out = (E2_mean - E_mean * E_mean) / (N_TOTAL * T * T);

    /* susceptibility: X = (<M^2> - <|M|>^2) * N / T */
    *X_out = (M2_mean - M_mean * M_mean) * N_TOTAL / T;
}

int main(void) {
    srand((unsigned)time(NULL));

    load_J("J.csv");
    printf("Loaded J.csv\n");

    FILE *fp = fopen("heat_mag.csv", "w");
    if (!fp) {
        fprintf(stderr, "Could not open heat_mag.csv\n");
        return 1;
    }
    fprintf(fp, "T,C,X\n");

    double T_c_C = T_MIN, C_max = -1.0;
    double T_c_X = T_MIN, X_max = -1.0;

    printf("Scanning temperature...\n");
    printf("%6s %10s %10s\n", "T", "C", "X");

    for (int t = 0; t < T_STEPS; t++) {
        T = T_MIN + T_STEP * t;
        init_spins();

        double C, X;
        measure(&C, &X);

        fprintf(fp, "%.2f,%.6f,%.6f\n", T, C, X);
        printf("%6.2f %10.4f %10.4f\n", T, C, X);

        if (C > C_max) { C_max = C; T_c_C = T; }
        if (X > X_max) { X_max = X; T_c_X = T; }
    }

    fclose(fp);

    printf("\n=== Critical temperature estimate ===\n");
    printf("Specific heat peak  : T_c = %.2f (C_max = %.4f)\n", T_c_C, C_max);
    printf("Susceptibility peak : T_c = %.2f (X_max = %.4f)\n", T_c_X, X_max);
    printf("\nSaved heat_mag.csv\n");

    return 0;
}