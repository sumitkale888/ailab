
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10
#define POP 100
#define GEN 500

int dist[N + 1][N + 1];

int population[POP][N];
int newPopulation[POP][N];

int bestRoute[N];
int bestDistance = 999999;

// Calculate total route distance
int calculateDistance(int route[])
{
    int total = 0;
    int current = 0;  // Warehouse

    for (int i = 0; i < N; i++)
    {
        total += dist[current][route[i]];
        current = route[i];
    }

    // Return to warehouse
    total += dist[current][0];

    return total;
}

// Generate random route
void generateRoute(int route[])
{
    for (int i = 0; i < N; i++)
        route[i] = i + 1;

    for (int i = N - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);

        int temp = route[i];
        route[i] = route[j];
        route[j] = temp;
    }
}

// Tournament selection
int selection()
{
    int best = rand() % POP;

    for (int i = 0; i < 5; i++)
    {
        int candidate = rand() % POP;

        if (calculateDistance(population[candidate]) <
            calculateDistance(population[best]))
        {
            best = candidate;
        }
    }

    return best;
}

// Order Crossover (OX)
void crossover(int p1[], int p2[], int child[])
{
    int start = rand() % N;
    int end = rand() % N;

    if (start > end)
    {
        int temp = start;
        start = end;
        end = temp;
    }

    for (int i = 0; i < N; i++)
        child[i] = -1;

    // Copy segment from first parent
    for (int i = start; i <= end; i++)
        child[i] = p1[i];

    // Fill remaining positions from second parent
    int pos = (end + 1) % N;

    for (int i = 0; i < N; i++)
    {
        int gene = p2[(end + 1 + i) % N];
        int found = 0;

        for (int j = 0; j < N; j++)
        {
            if (child[j] == gene)
            {
                found = 1;
                break;
            }
        }

        if (!found)
        {
            child[pos] = gene;
            pos = (pos + 1) % N;
        }
    }
}

// Mutation: Swap two locations
void mutation(int route[])
{
    if (rand() % 100 < 10)
    {
        int i = rand() % N;
        int j = rand() % N;

        int temp = route[i];
        route[i] = route[j];
        route[j] = temp;
    }
}

// Display route
void displayRoute(int route[])
{
    printf("Warehouse -> ");

    for (int i = 0; i < N; i++)
        printf("%d -> ", route[i]);

    printf("Warehouse\n");
}

int main()
{
    srand(time(NULL));

    // Input distance matrix
    printf("Enter distance matrix (11 x 11):\n");
    printf("0 = Warehouse, 1-10 = Customer locations\n\n");

    for (int i = 0; i <= N; i++)
    {
        for (int j = 0; j <= N; j++)
        {
            scanf("%d", &dist[i][j]);
        }
    }

    // Generate initial population
    for (int i = 0; i < POP; i++)
        generateRoute(population[i]);

    // Genetic Algorithm
    for (int generation = 0; generation < GEN; generation++)
    {
        int currentBest = 0;

        // Find best route in current population
        for (int i = 1; i < POP; i++)
        {
            if (calculateDistance(population[i]) <
                calculateDistance(population[currentBest]))
            {
                currentBest = i;
            }
        }

        int currentDistance =
            calculateDistance(population[currentBest]);

        // Update global best
        if (currentDistance < bestDistance)
        {
            bestDistance = currentDistance;

            for (int i = 0; i < N; i++)
                bestRoute[i] = population[currentBest][i];
        }

        // Elitism: Preserve best route
        for (int i = 0; i < N; i++)
            newPopulation[0][i] =
                population[currentBest][i];

        // Generate new population
        for (int i = 1; i < POP; i++)
        {
            int p1 = selection();
            int p2 = selection();

            crossover(population[p1],
                      population[p2],
                      newPopulation[i]);

            mutation(newPopulation[i]);
        }

        // Replace old population
        for (int i = 0; i < POP; i++)
        {
            for (int j = 0; j < N; j++)
            {
                population[i][j] = newPopulation[i][j];
            }
        }

        // Display improvement
        if (generation % 50 == 0)
        {
            printf("Generation %d: Distance = %d\n",
                   generation, bestDistance);
        }
    }

    // Final result
    printf("\nOptimal Route Found:\n");

    displayRoute(bestRoute);

    printf("Minimum Distance = %d\n", bestDistance);

    return 0;
}
