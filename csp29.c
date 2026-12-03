
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIGNALS 4
#define POP 50
#define GEN 100

#define MIN_GREEN 10
#define MAX_GREEN 60

// Traffic volume at each signal
int traffic[SIGNALS] = {100, 200, 150, 250};

int population[POP][SIGNALS];
int newPopulation[POP][SIGNALS];

int bestTiming[SIGNALS];

double bestWaiting = 999999;

// Calculate average waiting time
double calculateWaiting(int timing[])
{
    double totalWaiting = 0;
    int totalTraffic = 0;

    for (int i = 0; i < SIGNALS; i++)
    {
        // Higher green time reduces waiting
        double waiting = 60.0 - timing[i];

        if (waiting < 0)
            waiting = 0;

        totalWaiting += traffic[i] * waiting;
        totalTraffic += traffic[i];
    }

    return totalWaiting / totalTraffic;
}

// Generate random chromosome
void generateChromosome(int chromosome[])
{
    for (int i = 0; i < SIGNALS; i++)
    {
        chromosome[i] =
            MIN_GREEN + rand() % (MAX_GREEN - MIN_GREEN + 1);
    }
}

// Fitness function
double fitness(int chromosome[])
{
    return 1.0 / (1.0 + calculateWaiting(chromosome));
}

// Tournament selection
int selection()
{
    int best = rand() % POP;

    for (int i = 0; i < 3; i++)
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

// Single point crossover
void crossover(int p1[], int p2[], int child[])
{
    int point = rand() % (SIGNALS - 1) + 1;

    for (int i = 0; i < SIGNALS; i++)
    {
        if (i < point)
            child[i] = p1[i];
        else
            child[i] = p2[i];
    }
}

// Mutation
void mutation(int chromosome[])
{
    for (int i = 0; i < SIGNALS; i++)
    {
        if (rand() % 100 < 10)
        {
            chromosome[i] =
                MIN_GREEN + rand() %
                (MAX_GREEN - MIN_GREEN + 1);
        }
    }
}

// Display timings
void display(int timing[])
{
    for (int i = 0; i < SIGNALS; i++)
    {
        printf("Signal %d = %d seconds\n",
               i + 1, timing[i]);
    }
}

int main()
{
    srand(time(NULL));

    // Generate initial population
    for (int i = 0; i < POP; i++)
    {
        generateChromosome(population[i]);
    }

    // Find initial best solution
    int initialBest = 0;

    for (int i = 1; i < POP; i++)
    {
        if (calculateWaiting(population[i]) <
            calculateWaiting(population[initialBest]))
        {
            initialBest = i;
        }
    }

    double initialWaiting =
        calculateWaiting(population[initialBest]);

    // Genetic Algorithm
    for (int generation = 0;
         generation < GEN; generation++)
    {
        int currentBest = 0;

        // Find best chromosome
        for (int i = 1; i < POP; i++)
        {
            if (calculateWaiting(population[i]) <
                calculateWaiting(population[currentBest]))
            {
                currentBest = i;
            }
        }

        double currentWaiting =
            calculateWaiting(population[currentBest]);

        // Update global best
        if (currentWaiting < bestWaiting)
        {
            bestWaiting = currentWaiting;

            for (int i = 0; i < SIGNALS; i++)
                bestTiming[i] = population[currentBest][i];
        }

        // Elitism
        for (int i = 0; i < SIGNALS; i++)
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

        // Replace population
        for (int i = 0; i < POP; i++)
        {
            for (int j = 0; j < SIGNALS; j++)
            {
                population[i][j] =
                    newPopulation[i][j];
            }
        }
    }

    // Final output
    printf("\n===== INITIAL SIGNAL TIMINGS =====\n");
    display(population[0]);

    printf("\n===== OPTIMIZED SIGNAL TIMINGS =====\n");
    display(bestTiming);

    printf("\nInitial Average Waiting Time = %.2f\n",
           initialWaiting);

    printf("Optimized Average Waiting Time = %.2f\n",
           bestWaiting);

    printf("\nWaiting Time Reduction = %.2f\n",
           initialWaiting - bestWaiting);

    return 0;
}
