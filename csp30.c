
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define G 5
#define POP 50
#define GEN 200

// Generator maximum capacities
int capacity[G] = {150, 100, 120, 100, 150};

// Cost coefficients
double a[G] = {0.002, 0.003, 0.0015, 0.0025, 0.0018};
double b[G] = {7.0, 6.8, 7.2, 6.5, 7.1};
double c[G] = {100, 120, 90, 110, 95};

// Required electricity demand
int demand = 450;

int population[POP][G];
int newPopulation[POP][G];

int bestSchedule[G];
double bestCost = 999999999;

// Calculate total generation cost
double calculateCost(int schedule[])
{
    double total = 0;

    for (int i = 0; i < G; i++)
    {
        int p = schedule[i];

        total += a[i] * p * p +
                 b[i] * p + c[i];
    }

    return total;
}

// Repair chromosome to satisfy demand
void repair(int schedule[])
{
    int total = 0;

    for (int i = 0; i < G; i++)
    {
        if (schedule[i] < 0)
            schedule[i] = 0;

        if (schedule[i] > capacity[i])
            schedule[i] = capacity[i];

        total += schedule[i];
    }

    // Increase generation if demand is not met
    while (total < demand)
    {
        int i = rand() % G;

        if (schedule[i] < capacity[i])
        {
            schedule[i]++;
            total++;
        }
    }

    // Decrease generation if demand is exceeded
    while (total > demand)
    {
        int i = rand() % G;

        if (schedule[i] > 0)
        {
            schedule[i]--;
            total--;
        }
    }
}

// Generate random chromosome
void generateSchedule(int schedule[])
{
    for (int i = 0; i < G; i++)
    {
        schedule[i] = rand() % (capacity[i] + 1);
    }

    repair(schedule);
}

// Tournament selection
int selection()
{
    int best = rand() % POP;

    for (int i = 0; i < 3; i++)
    {
        int candidate = rand() % POP;

        if (calculateCost(population[candidate]) <
            calculateCost(population[best]))
        {
            best = candidate;
        }
    }

    return best;
}

// Single point crossover
void crossover(int p1[], int p2[], int child[])
{
    int point = rand() % (G - 1) + 1;

    for (int i = 0; i < G; i++)
    {
        if (i < point)
            child[i] = p1[i];
        else
            child[i] = p2[i];
    }

    repair(child);
}

// Mutation
void mutation(int schedule[])
{
    if (rand() % 100 < 20)
    {
        int i = rand() % G;
        int j = rand() % G;

        if (i != j)
        {
            int amount = 1 + rand() % 20;

            if (schedule[i] >= amount &&
                schedule[j] + amount <= capacity[j])
            {
                schedule[i] -= amount;
                schedule[j] += amount;
            }
        }
    }
}

// Display generation schedule
void display(int schedule[])
{
    int total = 0;

    for (int i = 0; i < G; i++)
    {
        printf("Generator G%d = %d MW\n",
               i + 1, schedule[i]);

        total += schedule[i];
    }

    printf("Total Generation = %d MW\n", total);
}

// Main function
int main()
{
    srand(time(NULL));

    // Generate initial population
    for (int i = 0; i < POP; i++)
    {
        generateSchedule(population[i]);
    }

    // Find initial best schedule
    int initialBest = 0;

    for (int i = 1; i < POP; i++)
    {
        if (calculateCost(population[i]) <
            calculateCost(population[initialBest]))
        {
            initialBest = i;
        }
    }

    double initialCost =
        calculateCost(population[initialBest]);

    // Genetic Algorithm
    for (int generation = 0;
         generation < GEN; generation++)
    {
        int currentBest = 0;

        // Find minimum cost schedule
        for (int i = 1; i < POP; i++)
        {
            if (calculateCost(population[i]) <
                calculateCost(population[currentBest]))
            {
                currentBest = i;
            }
        }

        double currentCost =
            calculateCost(population[currentBest]);

        // Update global best
        if (currentCost < bestCost)
        {
            bestCost = currentCost;

            for (int i = 0; i < G; i++)
            {
                bestSchedule[i] =
                    population[currentBest][i];
            }
        }

        // Elitism
        for (int i = 0; i < G; i++)
        {
            newPopulation[0][i] =
                population[currentBest][i];
        }

        // Selection, crossover and mutation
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
            for (int j = 0; j < G; j++)
            {
                population[i][j] =
                    newPopulation[i][j];
            }
        }
    }

    // Final output
    printf("\n===== INITIAL GENERATION =====\n");

    display(population[0]);

    printf("Initial Total Cost = %.2f\n", initialCost);

    printf("\n===== OPTIMAL GENERATION SCHEDULE =====\n");

    display(bestSchedule);

    printf("Minimum Generation Cost = %.2f\n",
           bestCost);

    return 0;
}
