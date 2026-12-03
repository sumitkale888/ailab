
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 8
#define POP 100
#define GEN 500

int productivity[N][N];

int population[POP][N];
int newPopulation[POP][N];

int bestAssignment[N];
int bestScore = -1;

// Calculate total productivity
int fitness(int chromosome[])
{
    int total = 0;

    for (int i = 0; i < N; i++)
    {
        total += productivity[i][chromosome[i]];
    }

    return total;
}

// Generate random assignment
void generateChromosome(int chromosome[])
{
    for (int i = 0; i < N; i++)
        chromosome[i] = i;

    for (int i = N - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);

        int temp = chromosome[i];
        chromosome[i] = chromosome[j];
        chromosome[j] = temp;
    }
}

// Tournament selection
int selection()
{
    int best = rand() % POP;

    for (int i = 0; i < 5; i++)
    {
        int candidate = rand() % POP;

        if (fitness(population[candidate]) >
            fitness(population[best]))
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

    // Copy section from first parent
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

// Swap mutation
void mutation(int chromosome[])
{
    if (rand() % 100 < 10)
    {
        int i = rand() % N;
        int j = rand() % N;

        int temp = chromosome[i];
        chromosome[i] = chromosome[j];
        chromosome[j] = temp;
    }
}

int main()
{
    srand(time(NULL));

    // Input productivity matrix
    printf("Enter productivity matrix (8 x 8):\n");

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            scanf("%d", &productivity[i][j]);
        }
    }

    // Generate initial population
    for (int i = 0; i < POP; i++)
    {
        generateChromosome(population[i]);
    }

    // Genetic Algorithm
    for (int generation = 0; generation < GEN; generation++)
    {
        int currentBest = 0;

        // Find best chromosome
        for (int i = 1; i < POP; i++)
        {
            if (fitness(population[i]) >
                fitness(population[currentBest]))
            {
                currentBest = i;
            }
        }

        int currentScore = fitness(population[currentBest]);

        // Update global best
        if (currentScore > bestScore)
        {
            bestScore = currentScore;

            for (int i = 0; i < N; i++)
                bestAssignment[i] = population[currentBest][i];
        }

        // Elitism: Preserve best chromosome
        for (int i = 0; i < N; i++)
            newPopulation[0][i] = population[currentBest][i];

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

        if (generation % 50 == 0)
        {
            printf("Generation %d: Productivity = %d\n",
                   generation, bestScore);
        }
    }

    // Display final assignment
    printf("\nOptimal Employee-Task Assignment:\n");

    for (int i = 0; i < N; i++)
    {
        printf("Employee E%d -> Task T%d (Productivity: %d)\n",
               i + 1,
               bestAssignment[i] + 1,
               productivity[i][bestAssignment[i]]);
    }

    printf("\nMaximum Total Productivity = %d\n", bestScore);

    return 0;
}
