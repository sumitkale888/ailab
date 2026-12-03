
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define POP 10
#define GEN 50
#define PARAM 4

// Possible learning rates
double learningRates[4] = {
    0.001, 0.01, 0.05, 0.1
};

// Possible batch sizes
int batchSizes[4] = {
    8, 16, 32, 64
};

int population[POP][PARAM];
int newPopulation[POP][PARAM];

int bestChromosome[PARAM];

double bestAccuracy = -1;

// Simulated validation accuracy
double calculateAccuracy(int chromosome[])
{
    double accuracy = 70.0;

    // Learning rate effect
    if (chromosome[0] == 1)
        accuracy += 8;
    else if (chromosome[0] == 2)
        accuracy += 5;
    else if (chromosome[0] == 0)
        accuracy += 3;

    // Hidden layer effect
    if (chromosome[1] == 1)
        accuracy += 7;
    else if (chromosome[1] == 2)
        accuracy += 5;

    // Neuron effect
    if (chromosome[2] == 2)
        accuracy += 6;
    else if (chromosome[2] == 3)
        accuracy += 3;
    else if (chromosome[2] == 1)
        accuracy += 2;

    // Batch size effect
    if (chromosome[3] == 2)
        accuracy += 5;
    else if (chromosome[3] == 1)
        accuracy += 3;
    else if (chromosome[3] == 3)
        accuracy += 2;

    return accuracy;
}

// Generate random chromosome
void generateChromosome(int chromosome[])
{
    chromosome[0] = rand() % 4;
    chromosome[1] = 1 + rand() % 3;
    chromosome[2] = rand() % 4;
    chromosome[3] = rand() % 4;
}

// Fitness function
double fitness(int chromosome[])
{
    return calculateAccuracy(chromosome);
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
    int point = 1 + rand() % (PARAM - 1);

    for (int i = 0; i < PARAM; i++)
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
    if (rand() % 100 < 20)
    {
        int gene = rand() % PARAM;

        if (gene == 0 || gene == 2 || gene == 3)
            chromosome[gene] = rand() % 4;

        else if (gene == 1)
            chromosome[gene] = 1 + rand() % 3;
    }
}

// Display chromosome
void display(int chromosome[])
{
    printf("Learning Rate = %.3f\n",
           learningRates[chromosome[0]]);

    printf("Hidden Layers = %d\n",
           chromosome[1]);

    printf("Neurons = %d\n",
           chromosome[2] == 0 ? 4 :
           chromosome[2] == 1 ? 8 :
           chromosome[2] == 2 ? 16 : 32);

    printf("Batch Size = %d\n",
           batchSizes[chromosome[3]]);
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

        double currentAccuracy =
            fitness(population[currentBest]);

        // Update global best
        if (currentAccuracy > bestAccuracy)
        {
            bestAccuracy = currentAccuracy;

            for (int i = 0; i < PARAM; i++)
            {
                bestChromosome[i] =
                    population[currentBest][i];
            }
        }

        // Display generation
        if (generation % 10 == 0)
        {
            printf("Generation %d: Accuracy = %.2f%%\n",
                   generation, bestAccuracy);
        }

        // Elitism
        for (int i = 0; i < PARAM; i++)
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
            for (int j = 0; j < PARAM; j++)
            {
                population[i][j] =
                    newPopulation[i][j];
            }
        }
    }

    // Final output
    printf("\n===== OPTIMIZED HYPERPARAMETERS =====\n");

    display(bestChromosome);

    printf("\nBest Validation Accuracy = %.2f%%\n",
           bestAccuracy);

    return 0;
}
