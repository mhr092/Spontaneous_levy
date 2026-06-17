/* env.c
 * Environment, food, and energy management
 * 2D toroidal environment
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "brain.h"

#define N_FOOD        50
#define FOOD_RADIUS   1.0
#define ENERGY_INIT   100.0
#define ENERGY_FOOD   10.0

extern int ENV_SIZE;

typedef struct {
    double x, y;
    int    eaten;
} Food;

Food food[N_FOOD];
double energy;

static double rand_range(double max) {
    return (double)rand() / ((double)RAND_MAX + 1.0) * max;
}

void init_food(void) {
    for (int i = 0; i < N_FOOD; i++) {
        food[i].x     = rand_range(ENV_SIZE);
        food[i].y     = rand_range(ENV_SIZE);
        food[i].eaten = 0;
    }
}

void init_energy(void) {
    energy = ENERGY_INIT;
}

double wrap(double val) {
    double s = (double)ENV_SIZE;
    val = fmod(val, s);
    if (val < 0.0) val += s;
    return val;
}

int update_energy(double x, double y, int moved) {
    if (moved)
        energy -= 1.0;

    for (int i = 0; i < N_FOOD; i++) {
        if (food[i].eaten) continue;
        double dx = fabs(x - food[i].x);
        double dy = fabs(y - food[i].y);
        if (dx > ENV_SIZE / 2.0) dx = ENV_SIZE - dx;
        if (dy > ENV_SIZE / 2.0) dy = ENV_SIZE - dy;
        double dist = sqrt(dx*dx + dy*dy);
        if (dist < FOOD_RADIUS) {
            food[i].eaten = 1;
            energy += ENERGY_FOOD;
        }
    }

    return (energy > 0.0) ? 1 : 0;
}

void get_inputs(double x, double y, double theta, double *inputs) {
    double min_dist = 1e9;
    double nearest_angle = 0.0;

    for (int i = 0; i < N_FOOD; i++) {
        if (food[i].eaten) continue;
        double dx = food[i].x - x;
        double dy = food[i].y - y;
        if (dx >  ENV_SIZE / 2.0) dx -= ENV_SIZE;
        if (dx < -ENV_SIZE / 2.0) dx += ENV_SIZE;
        if (dy >  ENV_SIZE / 2.0) dy -= ENV_SIZE;
        if (dy < -ENV_SIZE / 2.0) dy += ENV_SIZE;
        double dist = sqrt(dx*dx + dy*dy);
        if (dist < min_dist) {
            min_dist = dist;
            nearest_angle = atan2(dy, dx) - theta;
        }
    }

    double max_dist = sqrt(2.0) * ENV_SIZE / 2.0;
    inputs[0] = (min_dist / max_dist) * 2.0 - 1.0;
    inputs[1] = sin(nearest_angle);
    inputs[2] = cos(nearest_angle);
    inputs[3] = (energy / ENERGY_INIT) * 2.0 - 1.0;
}