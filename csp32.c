
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define FEATURES 20
#define SAMPLES 12
#define POP 30
#define GEN 100

// Sample dataset (12 samples, 20 features)
int data[SAMPLES][FEATURES] = {
    {1,1,1,1,1,0,0,1,0,1,0,1,0,1,0,0,1,0,1,0},
    {1,1,1,1,0,0,0,1,0,1,1,0,1,0,1,0,0,1,0,1},
    {1,1,1,0,1,0,0,1,0,1,0,0,1,1,0,1,0,1,0,0},
    {1,1,0,1,1,0,0,1,0,1,1,1,0,0,1,0,1,0,1,0},
    {1,0,1,1,1,0,0,1,0,1,0,1,1,0,0,1,0,1,0,1},
    {1,1,1,1,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0},

    {0,0,0,0,0,1,1,0,1,0,1,0,1,0,1,1,0,1,0,1},
    {0,0,0,0,1,1,1,0,1,0,0,1,0,1,0,1,1,0,1,0},
    {0,0,0,1,0,1,1,0,1,0,1,1,0,0,1,0,1,0,1,1},
    {0,0,1,0,0,1,1,0,1,0,0,0,1,1,0,1,0,1,0,1},
    {0,1,0,0,0,1,1,0,1,0,1,0,0,1,1,0,1,0,1,0},
    {0,0,0,0,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1}
};

// Class labels
int labels[SAMPLES] = {
    1,1,1,1,1,1,
    0,0,0,0,0,0
};

int population[POP][FEATURES];
int newPopulation[POP][FEATURES];

int bestChromosome[FEATURES];

double bestFitness = -999999;

// Count selected features
int countFeatures(int chromosome[])
{
    int count = 0;

    for (int i = 0; i < FEATURES; i++)
    {
        if (chromosome[i] == 1)
            count++;
    }

    return count;
}

// Classification accuracy using 1-NN
double accuracy(int chromosome[])
{
    int selected = countFeatures(chromosome);

    if (selected == 0)
        return 0;

    int correct = 0;

    // Leave-one-out evaluation
    for (int i = 0; i < SAMPLES; i++)
    {
        int minDistance = 999999;
        int predicted = -1;

        for (int j = 0; j < SAMPLES; j++)
        {
            if (i == j)
                continue;

            int distance = 0;

            for (int k = 0; k < FEATURES; k++)
            {
                if (chromosome[k] == 1)
                {
                    if (data[i][k] != data[j][k])
                        distance++;
                }
            }

            if (distance < minDistance)
            {
                minDistance = distance;
                predicted = labels[j];
            }
        }

        if (predicted == labels[i])
            correct++;
    }

    return (correct * 100.0) / SAMPLES;
}

// Fitness function
double fitness(int chromosome[])
{
    int selected = countFeatures(chromosome);

    if (selected == 0)
        return -999999;

    double acc = accuracy(chromosome);

    // Accuracy reward and feature penalty
    return acc - (0.5 * selected);
}

// Generate random chromosome
void generateChromosome(int chromosome[])
{
    for (int i = 0; i < FEATURES; i++)
    {
        chromosome[i] = rand() % 2;
    }

    // At least one feature must be selected
    if (countFeatures(chromosome) == 0)
        chromosome[rand() % FEATURES] = 1;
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
    int point = rand() % (FEATURES - 1) + 1;

    for (int i = 0; i < FEATURES; i++)
    {
        if (i < point)
            child[i] = p1[i];
        else
            child[i] = p2[i];
    }

    if (countFeatures(child) == 0)
        child[rand() % FEATURES] = 1;
}

// Mutation
void mutation(int chromosome[])
{
    if (rand() % 100 < 10)
    {
        int position = rand() % FEATURES;

        chromosome[position] =
            1 - chromosome[position];
    }

    if (countFeatures(chromosome) == 0)
        chromosome[rand() % FEATURES] = 1;
}

// Display chromosome
void displayChromosome(int chromosome[])
{
    for (int i = 0; i < FEATURES; i++)
    {
        printf("%d ", chromosome[i]);
    }

    printf("\n");
}

// Main function
int main()
{
    srand(time(NULL));

    // Generate initial population
    for (int i = 0; i < POP; i++)
    {
        generateChromosome(population[i]);
    }

    // Calculate accuracy using all features
    int allFeatures[FEATURES];

    for (int i = 0; i < FEATURES; i++)
        allFeatures[i] = 1;

    double initialAccuracy = accuracy(allFeatures);

    // Genetic Algorithm
    for (int generation = 0;
         generation < GEN; generation++)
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

        // Update global best
        if (fitness(population[currentBest]) >
            bestFitness)
        {
            bestFitness = fitness(population[currentBest]);

            for (int i = 0; i < FEATURES; i++)
            {
                bestChromosome[i] =
                    population[currentBest][i];
            }
        }

        // Elitism
        for (int i = 0; i < FEATURES; i++)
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

        // Replace population
        for (int i = 0; i < POP; i++)
        {
            for (int j = 0; j < FEATURES; j++)
            {
                population[i][j] =
                    newPopulation[i][j];
            }
        }
    }

    // Final output
    printf("\n===== ALL FEATURES =====\n");

    printf("Total Features = %d\n", FEATURES);
    printf("Classification Accuracy = %.2f%%\n",
           initialAccuracy);

    printf("\n===== SELECTED FEATURES =====\n");

    printf("Best Chromosome: ");
    displayChromosome(bestChromosome);

    printf("Selected Feature Count = %d\n",
           countFeatures(bestChromosome));

    printf("Selected Features: ");

    for (int i = 0; i < FEATURES; i++)
    {
        if (bestChromosome[i] == 1)
            printf("F%d ", i + 1);
    }

    printf("\n");

    printf("Selected Feature Accuracy = %.2f%%\n",
           accuracy(bestChromosome));

    printf("Best Fitness = %.2f\n", bestFitness);

    return 0;
}
