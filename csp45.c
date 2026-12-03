
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10
#define PARTICLES 20
#define ITERATIONS 100
#define INF 999999

// Network transmission cost
int cost[N][N] = {
    {0, 4, 3, 0, 0, 0, 0, 0, 0, 0},
    {4, 0, 0, 5, 2, 0, 0, 0, 0, 0},
    {3, 0, 0, 0, 6, 4, 0, 0, 0, 0},
    {0, 5, 0, 0, 0, 0, 3, 0, 0, 0},
    {0, 2, 6, 0, 0, 2, 0, 4, 0, 0},
    {0, 0, 4, 0, 2, 0, 0, 0, 5, 0},
    {0, 0, 0, 3, 0, 0, 0, 2, 0, 6},
    {0, 0, 0, 0, 4, 0, 2, 0, 3, 0},
    {0, 0, 0, 0, 0, 5, 0, 3, 0, 4},
    {0, 0, 0, 0, 0, 0, 6, 0, 4, 0}
};

// Network transmission delay
int delay[N][N] = {
    {0, 3, 2, 0, 0, 0, 0, 0, 0, 0},
    {3, 0, 0, 4, 2, 0, 0, 0, 0, 0},
    {2, 0, 0, 0, 5, 3, 0, 0, 0, 0},
    {0, 4, 0, 0, 0, 0, 2, 0, 0, 0},
    {0, 2, 5, 0, 0, 2, 0, 3, 0, 0},
    {0, 0, 3, 0, 2, 0, 0, 0, 4, 0},
    {0, 0, 0, 2, 0, 0, 0, 2, 0, 5},
    {0, 0, 0, 0, 3, 0, 2, 0, 3, 0},
    {0, 0, 0, 0, 0, 4, 0, 3, 0, 2},
    {0, 0, 0, 0, 0, 0, 5, 0, 2, 0}
};

typedef struct
{
    int path[N];
    int length;
    int pBest[N];
    int pBestLength;
    double pBestFitness;
    double velocity;
} Particle;

Particle swarm[PARTICLES];

int gBest[N];
int gBestLength = 0;

double gBestFitness = INF;

// Calculate path fitness
double fitness(int path[], int length)
{
    double totalCost = 0;
    double totalDelay = 0;

    for (int i = 0; i < length - 1; i++)
    {
        int u = path[i];
        int v = path[i + 1];

        if (cost[u][v] == 0)
            return INF;

        totalCost += cost[u][v];
        totalDelay += delay[u][v];
    }

    // Combined cost and delay
    return totalCost + totalDelay;
}

// Generate random valid path using DFS
int generatePathUtil(int path[], int *length,
                     int current, int visited[])
{
    visited[current] = 1;
    path[(*length)++] = current;

    if (current == N - 1)
        return 1;

    int neighbors[N];
    int count = 0;

    for (int i = 0; i < N; i++)
    {
        if (cost[current][i] > 0 && !visited[i])
            neighbors[count++] = i;
    }

    // Randomize neighbors
    for (int i = count - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);

        int temp = neighbors[i];
        neighbors[i] = neighbors[j];
        neighbors[j] = temp;
    }

    for (int i = 0; i < count; i++)
    {
        if (generatePathUtil(path, length,
                             neighbors[i], visited))
            return 1;
    }

    visited[current] = 0;
    (*length)--;

    return 0;
}

// Generate particle
void generateParticle(Particle *p)
{
    int visited[N] = {0};

    p->length = 0;

    generatePathUtil(p->path, &p->length,
                     0, visited);

    p->pBestLength = p->length;

    for (int i = 0; i < p->length; i++)
    {
        p->pBest[i] = p->path[i];
    }

    p->pBestFitness =
        fitness(p->path, p->length);

    p->velocity = 0;
}

// Initialize swarm
void initialize()
{
    for (int i = 0; i < PARTICLES; i++)
    {
        generateParticle(&swarm[i]);

        if (swarm[i].pBestFitness < gBestFitness)
        {
            gBestFitness = swarm[i].pBestFitness;
            gBestLength = swarm[i].pBestLength;

            for (int j = 0; j < gBestLength; j++)
                gBest[j] = swarm[i].pBest[j];
        }
    }
}

// Update particle using pBest and gBest
void updateParticle(Particle *p)
{
    // PSO velocity update (simplified)
    double r1 = (double)rand() / RAND_MAX;
    double r2 = (double)rand() / RAND_MAX;

    p->velocity =
        0.5 * p->velocity +
        1.5 * r1 + 1.5 * r2;

    // Discrete path update:
    // Learn from pBest and gBest
    if (rand() % 100 < 50)
    {
        int visited[N] = {0};
        int length = 0;

        // Copy pBest
        for (int i = 0; i < p->pBestLength; i++)
        {
            p->path[length++] = p->pBest[i];
            visited[p->pBest[i]] = 1;
        }

        p->length = length;
    }
    else if (rand() % 100 < 50)
    {
        int visited[N] = {0};
        int length = 0;

        // Copy gBest
        for (int i = 0; i < gBestLength; i++)
        {
            p->path[length++] = gBest[i];
            visited[gBest[i]] = 1;
        }

        p->length = length;
    }
    else
    {
        generatePathUtil(p->path, &p->length,
                         0, (int[N]){0});
    }

    // Update pBest
    double currentFitness =
        fitness(p->path, p->length);

    if (currentFitness < p->pBestFitness)
    {
        p->pBestFitness = currentFitness;
        p->pBestLength = p->length;

        for (int i = 0; i < p->length; i++)
            p->pBest[i] = p->path[i];
    }

    // Update gBest
    if (p->pBestFitness < gBestFitness)
    {
        gBestFitness = p->pBestFitness;
        gBestLength = p->pBestLength;

        for (int i = 0; i < gBestLength; i++)
            gBest[i] = p->pBest[i];
    }
}

// Display route
void displayPath(int path[], int length)
{
    for (int i = 0; i < length; i++)
    {
        printf("R%d", path[i] + 1);

        if (i < length - 1)
            printf(" -> ");
    }

    printf("\n");
}

int main()
{
    srand(time(NULL));

    initialize();

    printf("Initial Best Fitness = %.2f\n",
           gBestFitness);

    // PSO iterations
    for (int iter = 0; iter < ITERATIONS; iter++)
    {
        for (int i = 0; i < PARTICLES; i++)
        {
            updateParticle(&swarm[i]);
        }

        if (iter % 20 == 0)
        {
            printf("Iteration %d: Best Cost = %.2f\n",
                   iter, gBestFitness);
        }
    }

    // Final result
    printf("\n===== OPTIMIZED NETWORK PATH =====\n");

    printf("Source = R1\n");
    printf("Destination = R10\n");

    printf("Best Route: ");
    displayPath(gBest, gBestLength);

    printf("Minimum Routing Cost and Delay = %.2f\n",
           gBestFitness);

    return 0;
}
