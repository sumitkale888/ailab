
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 11
#define ANTS 30
#define ITERATIONS 100

#define ALPHA 1.0
#define BETA 5.0
#define RHO 0.5
#define Q 100.0

// Distance matrix
// 0 = Warehouse
// 1 to 10 = Customer locations

int distance[N][N] = {
    {0, 12, 10, 19, 8, 15, 14, 20, 18, 11, 16},
    {12, 0, 9, 15, 10, 18, 20, 14, 16, 13, 17},
    {10, 9, 0, 12, 14, 16, 11, 18, 15, 20, 13},
    {19, 15, 12, 0, 17, 10, 14, 16, 13, 18, 11},
    {8, 10, 14, 17, 0, 12, 15, 19, 11, 16, 20},
    {15, 18, 16, 10, 12, 0, 9, 14, 17, 13, 19},
    {14, 20, 11, 14, 15, 9, 0, 12, 16, 10, 18},
    {20, 14, 18, 16, 19, 14, 12, 0, 10, 15, 13},
    {18, 16, 15, 13, 11, 17, 16, 10, 0, 9, 14},
    {11, 13, 20, 18, 16, 13, 10, 15, 9, 0, 12},
    {16, 17, 13, 11, 20, 19, 18, 13, 14, 12, 0}
};

// Pheromone matrix
double pheromone[N][N];

// Ant paths
int path[ANTS][N + 1];

// Path lengths
double pathLength[ANTS];

// Best route
int bestRoute[N + 1];

double bestDistance = 999999;

// Calculate total route distance
double calculateDistance(int route[])
{
    double total = 0;

    for (int i = 0; i < N; i++)
    {
        total += distance[route[i]][route[i + 1]];
    }

    return total;
}

// Initialize pheromone
void initializePheromone()
{
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            pheromone[i][j] = 1.0;
        }
    }
}

// Select next city using probability
int selectNextCity(int current, int visited[])
{
    double probability[N];
    double total = 0;

    for (int i = 0; i < N; i++)
    {
        probability[i] = 0;

        if (!visited[i] && distance[current][i] > 0)
        {
            double heuristic =
                1.0 / distance[current][i];

            probability[i] =
                pow(pheromone[current][i], ALPHA) *
                pow(heuristic, BETA);

            total += probability[i];
        }
    }

    // Roulette wheel selection
    double randomValue =
        ((double)rand() / RAND_MAX) * total;

    double cumulative = 0;

    for (int i = 0; i < N; i++)
    {
        cumulative += probability[i];

        if (randomValue <= cumulative &&
            probability[i] > 0)
        {
            return i;
        }
    }

    // Fallback
    for (int i = 0; i < N; i++)
    {
        if (!visited[i])
            return i;
    }

    return 0;
}

// Generate route for each ant
void generateRoute(int ant)
{
    int visited[N] = {0};

    int current = 0;

    path[ant][0] = 0;
    visited[0] = 1;

    // Visit all customer locations
    for (int i = 1; i < N; i++)
    {
        int next = selectNextCity(current, visited);

        path[ant][i] = next;

        visited[next] = 1;

        current = next;
    }

    // Return to warehouse
    path[ant][N] = 0;

    pathLength[ant] =
        calculateDistance(path[ant]);
}

// Pheromone evaporation
void evaporatePheromone()
{
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            pheromone[i][j] *= (1.0 - RHO);
        }
    }
}

// Pheromone deposition
void depositPheromone()
{
    for (int ant = 0; ant < ANTS; ant++)
    {
        double deposit = Q / pathLength[ant];

        for (int i = 0; i < N; i++)
        {
            int u = path[ant][i];
            int v = path[ant][i + 1];

            pheromone[u][v] += deposit;
            pheromone[v][u] += deposit;
        }
    }
}

// Display route
void displayRoute(int route[])
{
    printf("Warehouse -> ");

    for (int i = 1; i < N; i++)
    {
        printf("C%d -> ", route[i]);
    }

    printf("Warehouse\n");
}

// Display improvement graph
void displayGraph(double history[])
{
    double min = history[0];
    double max = history[0];

    for (int i = 1; i < ITERATIONS; i++)
    {
        if (history[i] < min)
            min = history[i];

        if (history[i] > max)
            max = history[i];
    }

    printf("\n===== ROUTE IMPROVEMENT GRAPH =====\n");

    for (int i = 0; i < ITERATIONS; i += 10)
    {
        int stars = 1;

        if (max > min)
        {
            stars = 1 + (int)(
                39.0 * (max - history[i]) / (max - min)
            );
        }

        printf("Iteration %3d | ", i);

        for (int j = 0; j < stars; j++)
            printf("*");

        printf(" %.2f\n", history[i]);
    }
}

int main()
{
    srand(42);

    double history[ITERATIONS];

    initializePheromone();

    // ACO iterations
    for (int iter = 0; iter < ITERATIONS; iter++)
    {
        // Generate routes for all ants
        for (int ant = 0; ant < ANTS; ant++)
        {
            generateRoute(ant);

            // Update global best
            if (pathLength[ant] < bestDistance)
            {
                bestDistance = pathLength[ant];

                for (int i = 0; i <= N; i++)
                {
                    bestRoute[i] = path[ant][i];
                }
            }
        }

        // Evaporation
        evaporatePheromone();

        // Deposition
        depositPheromone();

        history[iter] = bestDistance;

        if (iter % 10 == 0)
        {
            printf("Iteration %d: Best Distance = %.2f\n",
                   iter, bestDistance);
        }
    }

    // Final result
    printf("\n===== OPTIMAL DELIVERY ROUTE =====\n");

    displayRoute(bestRoute);

    printf("Minimum Total Distance = %.2f\n",
           bestDistance);

    // Display graph
    displayGraph(history);

    return 0;
}
