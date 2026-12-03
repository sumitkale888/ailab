
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SUBJECTS 10
#define DAYS 5
#define SLOTS 3
#define TOTAL 15
#define POP 100
#define GEN 1000

int conflict[SUBJECTS][SUBJECTS];

int population[POP][SUBJECTS];
int newPopulation[POP][SUBJECTS];

int bestTimetable[SUBJECTS];
int bestFitness = 999999;

// Calculate number of conflicts
int fitness(int timetable[])
{
    int conflicts = 0;

    for (int i = 0; i < SUBJECTS; i++)
    {
        for (int j = i + 1; j < SUBJECTS; j++)
        {
            if (conflict[i][j] == 1 &&
                timetable[i] == timetable[j])
            {
                conflicts++;
            }
        }
    }

    return conflicts;
}

// Generate random timetable
void generateTimetable(int timetable[])
{
    for (int i = 0; i < SUBJECTS; i++)
    {
        timetable[i] = rand() % TOTAL;
    }
}

// Tournament selection
int selection()
{
    int best = rand() % POP;

    for (int i = 0; i < 5; i++)
    {
        int candidate = rand() % POP;

        if (fitness(population[candidate]) <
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
    int point = rand() % SUBJECTS;

    for (int i = 0; i < SUBJECTS; i++)
    {
        if (i < point)
            child[i] = p1[i];
        else
            child[i] = p2[i];
    }
}

// Mutation
void mutation(int timetable[])
{
    if (rand() % 100 < 10)
    {
        int pos = rand() % SUBJECTS;

        timetable[pos] = rand() % TOTAL;
    }
}

// Display timetable
void displayTimetable(int timetable[])
{
    for (int i = 0; i < SUBJECTS; i++)
    {
        int day = timetable[i] / SLOTS;
        int slot = timetable[i] % SLOTS;

        printf("Subject S%d -> Day %d, Slot %d\n",
               i + 1, day + 1, slot + 1);
    }
}

int main()
{
    srand(time(NULL));

    // Input conflict matrix
    printf("Enter conflict matrix (10 x 10):\n");
    printf("1 = Conflict, 0 = No conflict\n\n");

    for (int i = 0; i < SUBJECTS; i++)
    {
        for (int j = 0; j < SUBJECTS; j++)
        {
            scanf("%d", &conflict[i][j]);
        }
    }

    // Generate initial population
    for (int i = 0; i < POP; i++)
    {
        generateTimetable(population[i]);
    }

    // Genetic Algorithm
    for (int generation = 0; generation < GEN; generation++)
    {
        int currentBest = 0;

        // Find timetable with minimum conflicts
        for (int i = 1; i < POP; i++)
        {
            if (fitness(population[i]) <
                fitness(population[currentBest]))
            {
                currentBest = i;
            }
        }

        int currentFitness =
            fitness(population[currentBest]);

        // Update best timetable
        if (currentFitness < bestFitness)
        {
            bestFitness = currentFitness;

            for (int i = 0; i < SUBJECTS; i++)
            {
                bestTimetable[i] =
                    population[currentBest][i];
            }
        }

        // Elitism
        for (int i = 0; i < SUBJECTS; i++)
        {
            newPopulation[0][i] =
                population[currentBest][i];
        }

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
            for (int j = 0; j < SUBJECTS; j++)
            {
                population[i][j] =
                    newPopulation[i][j];
            }
        }

        if (generation % 100 == 0)
        {
            printf("Generation %d: Conflicts = %d\n",
                   generation, bestFitness);
        }

        if (bestFitness == 0)
            break;
    }

    // Display result
    printf("\nOptimized Examination Timetable:\n");

    displayTimetable(bestTimetable);

    printf("\nMinimum Conflicts = %d\n", bestFitness);

    if (bestFitness == 0)
        printf("Conflict-free timetable found!\n");
    else
        printf("Minimum-conflict timetable found.\n");

    return 0;
}
