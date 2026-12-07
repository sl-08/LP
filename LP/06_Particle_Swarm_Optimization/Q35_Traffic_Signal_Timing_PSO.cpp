#include<iostream>
#include<cstdlib>
#include<ctime>
using namespace std;

#define POP 6
#define N 4
#define MIN_TIME 10
#define MAX_TIME 90

double w = 0.5, c1 = 1.5, c2 = 1.5;
double position[POP][N];
double velocity[POP][N];
double pbest[POP][N];
double pbestFit[POP];
double gbest[N];
double gbestFit = -1.0;

// Traffic arrival rates (vehicles per minute) for 4 directions
double arrivalRate[N] = {12.0, 18.0, 10.0, 15.0};

// Calculate average waiting time for a given signal timing set
double avgWaitingTime(double x[]) {
    double totalWait = 0.0;
    double cycleTime = 0.0;

    for (int i = 0; i < N; i++) {
        cycleTime += x[i];
    }

    for (int i = 0; i < N; i++) {
        double redTime = cycleTime - x[i];
        if (redTime < 0) redTime = 0;
        // Simplified average waiting time formula based on red phase and arrival rate
        double wait = (redTime * redTime) / (2.0 * cycleTime) + (arrivalRate[i] * redTime) / 20.0;
        totalWait += wait;
    }

    return totalWait / N;
}

// Higher fitness means lower average waiting time
double fitness(double x[]) {
    double wait = avgWaitingTime(x);
    return 1000.0 / (1.0 + wait);
}

// Update personal best for each particle
void updatePbest() {
    for (int i = 0; i < POP; i++) {
        double f = fitness(position[i]);
        if (f > pbestFit[i]) {
            pbestFit[i] = f;
            for (int j = 0; j < N; j++) {
                pbest[i][j] = position[i][j];
            }
        }
    }
}

// Update global best across all particles
void updateGbest() {
    for (int i = 0; i < POP; i++) {
        if (pbestFit[i] > gbestFit) {
            gbestFit = pbestFit[i];
            for (int j = 0; j < N; j++) {
                gbest[j] = pbest[i][j];
            }
        }
    }
}

// Update particle velocities
void updateVelocity() {
    for (int i = 0; i < POP; i++) {
        for (int j = 0; j < N; j++) {
            double r1 = (double)rand() / RAND_MAX;
            double r2 = (double)rand() / RAND_MAX;

            velocity[i][j] = w * velocity[i][j]
                + c1 * r1 * (pbest[i][j] - position[i][j])
                + c2 * r2 * (gbest[j] - position[i][j]);
        }
    }
}

// Update positions and enforce min/max signal duration limits
void updatePosition() {
    for (int i = 0; i < POP; i++) {
        for (int j = 0; j < N; j++) {
            position[i][j] += velocity[i][j];

            if (position[i][j] < MIN_TIME)
                position[i][j] = MIN_TIME;
            if (position[i][j] > MAX_TIME)
                position[i][j] = MAX_TIME;
        }
    }
}

int main() {
    srand(1);

    // Random initialization of positions and velocities
    for (int i = 0; i < POP; i++) {
        for (int j = 0; j < N; j++) {
            position[i][j] = MIN_TIME + rand() % (MAX_TIME - MIN_TIME + 1);
            velocity[i][j] = (rand() % 11) - 5;
            pbest[i][j] = position[i][j];
        }
        pbestFit[i] = fitness(position[i]);
    }

    updateGbest();

    cout << "Smart City Traffic Signal Optimization using PSO\n";
    cout << "Initial Best Fitness: " << gbestFit << endl;
    cout << "\nFitness Improvement Over Iterations:\n";

    int iterations = 30;
    for (int it = 1; it <= iterations; it++) {
        updateVelocity();
        updatePosition();
        updatePbest();
        updateGbest();

        // Simple text plot of fitness progress every 5 iterations
        if (it % 5 == 0 || it == 1) {
            int bars = (int)(gbestFit / 20.0);
            if (bars > 40) bars = 40;
            cout << "Iter " << it << " | Fitness: " << gbestFit << " | ";
            for (int b = 0; b < bars; b++) cout << "*";
            cout << endl;
        }
    }

    cout << "\nOptimized Green Signal Timings:\n";
    for (int i = 0; i < N; i++) {
        cout << "Signal " << i + 1 << " : " << gbest[i] << " sec\n";
    }

    cout << "Minimum Average Waiting Time: " << avgWaitingTime(gbest) << " sec\n";
    cout << "Best Fitness Score: " << gbestFit << endl;

    return 0;
}