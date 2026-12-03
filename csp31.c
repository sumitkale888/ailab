
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10
#define POP 50
#define GEN 100

#define INF 999999

// Network adjacency matrix
int graph[N][N] = {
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

// Source and destination
int source = 0;
int destination = 9;

typedef struct
{
    int path[N];
    int length;
    int cost;
} Chromosome;

Chromosome population[POP];
Chromosome newPopulation[POP];

Chromosome bestRoute;

// Calculate route cost
int calculateCost(Chromosome c)
{
    int total = 0;

    for (int i = 0; i < c.length - 1; i++)
    {
        int u = c.path[i];
        int v = c.path[i + 1];

        if (graph[u][v] == 0)
            return INF;

        total += graph[u][v];
    }

    return total;
}

// Generate a random valid path using DFS
int generatePathUtil(Chromosome *c,
                     int current,
                     int visited[])
{
    visited[current] = 1;

    c->path[c->length++] = current;

    if (current == destination)
        return 1;

    int neighbors[N];
    int count = 0;

    for (int i = 0; i < N; i++)
    {
        if (graph[current][i] > 0 && !visited[i])
        {
            neighbors[count++] = i;
        }
    }

    // Randomize neighbor order
    for (int i = count - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);

        int temp = neighbors[i];
        neighbors[i] = neighbors[j];
        neighbors[j] = temp;
    }

    for (int i = 0; i < count; i++)
    {
        if (generatePathUtil(c, neighbors[i], visited))
            return 1;
    }

    visited[current] = 0;
    c->length--;

    return 0;
}

// Generate chromosome
void generateRoute(Chromosome *c)
{
    int visited[N] = {0};

    c->length = 0;

    if (!generatePathUtil(c, source, visited))
    {
        c->length = 0;
        c->cost = INF;
        return;
    }

    c->cost = calculateCost(*c);
}

// Tournament selection
int selection()
{
    int best = rand() % POP;

    for (int i = 0; i < 3; i++)
    {
        int candidate = rand() % POP;

        if (population[candidate].cost <
            population[best].cost)
        {
            best = candidate;
        }
    }

    return best;
}

// Crossover using common router
void crossover(Chromosome p1,
               Chromosome p2,
               Chromosome *child)
{
    int common = -1;

    // Find common intermediate router
    for (int i = 1; i < p1.length - 1; i++)
    {
        for (int j = 1; j < p2.length - 1; j++)
        {
            if (p1.path[i] == p2.path[j])
            {
                common = p1.path[i];
                break;
            }
        }

        if (common != -1)
            break;
    }

    if (common == -1)
    {
        *child = p1;
        return;
    }

    child->length = 0;

    // Copy first parent's path up to common router
    int pos1 = 0;

    while (p1.path[pos1] != common)
    {
        child->path[child->length++] =
            p1.path[pos1++];
    }

    child->path[child->length++] = common;

    // Find common router in second parent
    int pos2 = 0;

    while (p2.path[pos2] != common)
        pos2++;

    // Copy remaining path from second parent
    for (int i = pos2 + 1; i < p2.length; i++)
    {
        child->path[child->length++] = p2.path[i];
    }

    child->cost = calculateCost(*child);
}

// Mutation
void mutation(Chromosome *c)
{
    if (rand() % 100 < 20)
    {
        generateRoute(c);
    }
}

// Display route
void displayRoute(Chromosome c)
{
    for (int i = 0; i < c.length; i++)
    {
        printf("R%d", c.path[i] + 1);

        if (i < c.length - 1)
            printf(" -> ");
    }

    printf("\n");
}

int main()
{
    srand(time(NULL));

    // Generate initial population
    for (int i = 0; i < POP; i++)
    {
        generateRoute(&population[i]);
    }

    // Genetic Algorithm
    for (int generation = 0;
         generation < GEN; generation++)
    {
        int currentBest = 0;

        // Find best route
        for (int i = 1; i < POP; i++)
        {
            if (population[i].cost <
                population[currentBest].cost)
            {
                currentBest = i;
            }
        }

        // Update global best
        if (population[currentBest].cost <
            bestRoute.cost)
        {
            bestRoute = population[currentBest];
        }

        // Elitism
        newPopulation[0] = population[currentBest];

        // Selection, crossover and mutation
        for (int i = 1; i < POP; i++)
        {
            int p1 = selection();
            int p2 = selection();

            crossover(population[p1],
                      population[p2],
                      &newPopulation[i]);

            mutation(&newPopulation[i]);
        }

        // Replace population
        for (int i = 0; i < POP; i++)
        {
            population[i] = newPopulation[i];
        }

        if (generation % 20 == 0)
        {
            printf("Generation %d: Minimum Cost = %d\n",
                   generation, bestRoute.cost);
        }
    }

    // Final result
    printf("\n===== OPTIMIZED NETWORK ROUTE =====\n");

    printf("Source: R1\n");
    printf("Destination: R10\n");

    printf("Best Route: ");
    displayRoute(bestRoute);

    printf("Minimum Routing Cost = %d\n",
           bestRoute.cost);

    return 0;
}
