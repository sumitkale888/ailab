
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define SIZE 8
#define PARTICLES 20
#define ITERATIONS 100
#define THRESHOLDS 2

// Hardcoded grayscale image
int image[SIZE][SIZE] = {
    {20, 25, 30, 35, 40, 45, 50, 55},
    {22, 28, 32, 38, 42, 48, 52, 58},
    {25, 30, 35, 40, 45, 50, 55, 60},
    {65, 70, 75, 80, 85, 90, 95, 100},
    {110, 115, 120, 125, 130, 135, 140, 145},
    {150, 155, 160, 165, 170, 175, 180, 185},
    {190, 195, 200, 205, 210, 215, 220, 225},
    {200, 205, 210, 215, 220, 225, 230, 240}
};

typedef struct
{
    double position[THRESHOLDS];
    double velocity[THRESHOLDS];

    double pBest[THRESHOLDS];
    double pBestFitness;

} Particle;

Particle swarm[PARTICLES];

double gBest[THRESHOLDS];
double gBestFitness = -1;

// Calculate Otsu between-class variance
double calculateFitness(double threshold[])
{
    int histogram[256] = {0};

    int totalPixels = SIZE * SIZE;

    // Create histogram
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            histogram[image[i][j]]++;
        }
    }

    // Sort thresholds
    int t1 = (int)threshold[0];
    int t2 = (int)threshold[1];

    if (t1 > t2)
    {
        int temp = t1;
        t1 = t2;
        t2 = temp;
    }

    if (t1 == t2)
        return 0;

    double totalMean = 0;

    for (int i = 0; i < 256; i++)
    {
        totalMean += i * histogram[i];
    }

    totalMean /= totalPixels;

    double variance = 0;

    // Calculate between-class variance
    for (int c = 0; c < 3; c++)
    {
        int start, end;

        if (c == 0)
        {
            start = 0;
            end = t1;
        }
        else if (c == 1)
        {
            start = t1 + 1;
            end = t2;
        }
        else
        {
            start = t2 + 1;
            end = 255;
        }

        double weight = 0;
        double mean = 0;

        for (int i = start; i <= end; i++)
        {
            weight += histogram[i];
            mean += i * histogram[i];
        }

        if (weight == 0)
            return 0;

        weight /= totalPixels;
        mean /= (weight * totalPixels);

        variance += weight *
                    (mean - totalMean) *
                    (mean - totalMean);
    }

    return variance;
}

// Initialize particles
void initialize()
{
    for (int i = 0; i < PARTICLES; i++)
    {
        for (int j = 0; j < THRESHOLDS; j++)
        {
            swarm[i].position[j] = rand() % 256;

            swarm[i].velocity[j] = 0;

            swarm[i].pBest[j] =
                swarm[i].position[j];
        }

        // Ensure different thresholds
        if ((int)swarm[i].position[0] ==
            (int)swarm[i].position[1])
        {
            swarm[i].position[1] =
                (int)swarm[i].position[0] + 1;

            if (swarm[i].position[1] > 255)
                swarm[i].position[1] = 254;
        }

        swarm[i].pBestFitness =
            calculateFitness(swarm[i].position);

        // Update global best
        if (swarm[i].pBestFitness > gBestFitness)
        {
            gBestFitness = swarm[i].pBestFitness;

            for (int j = 0; j < THRESHOLDS; j++)
            {
                gBest[j] = swarm[i].position[j];
            }
        }
    }
}

// PSO position and velocity update
void updateParticle(Particle *p)
{
    double w = 0.7;
    double c1 = 1.5;
    double c2 = 1.5;

    for (int j = 0; j < THRESHOLDS; j++)
    {
        double r1 = (double)rand() / RAND_MAX;
        double r2 = (double)rand() / RAND_MAX;

        // Velocity update
        p->velocity[j] =
            w * p->velocity[j]
            + c1 * r1 * (p->pBest[j] -
                         p->position[j])
            + c2 * r2 * (gBest[j] -
                         p->position[j]);

        // Position update
        p->position[j] += p->velocity[j];

        // Keep threshold within 0-255
        if (p->position[j] < 0)
            p->position[j] = 0;

        if (p->position[j] > 255)
            p->position[j] = 255;
    }

    // Evaluate new position
    double currentFitness =
        calculateFitness(p->position);

    // Update personal best
    if (currentFitness > p->pBestFitness)
    {
        p->pBestFitness = currentFitness;

        for (int j = 0; j < THRESHOLDS; j++)
        {
            p->pBest[j] = p->position[j];
        }
    }

    // Update global best
    if (p->pBestFitness > gBestFitness)
    {
        gBestFitness = p->pBestFitness;

        for (int j = 0; j < THRESHOLDS; j++)
        {
            gBest[j] = p->pBest[j];
        }
    }
}

// Display original image
void displayOriginal()
{
    printf("\nOriginal Image:\n");

    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            printf("%3d ", image[i][j]);
        }

        printf("\n");
    }
}

// Display segmented image
void displaySegmented()
{
    int t1 = (int)gBest[0];
    int t2 = (int)gBest[1];

    if (t1 > t2)
    {
        int temp = t1;
        t1 = t2;
        t2 = temp;
    }

    printf("\nSegmented Image:\n");

    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            int pixel = image[i][j];

            if (pixel <= t1)
                printf("%3d ", 0);

            else if (pixel <= t2)
                printf("%3d ", 127);

            else
                printf("%3d ", 255);
        }

        printf("\n");
    }
}

int main()
{
    srand(time(NULL));

    // Display original image
    displayOriginal();

    // Initialize swarm
    initialize();

    // PSO iterations
    for (int iter = 0;
         iter < ITERATIONS; iter++)
    {
        for (int i = 0; i < PARTICLES; i++)
        {
            updateParticle(&swarm[i]);
        }

        if (iter % 20 == 0)
        {
            printf("\nIteration %d: Fitness = %.2f",
                   iter, gBestFitness);
        }
    }

    // Final optimized thresholds
    printf("\n\n===== OPTIMAL THRESHOLDS =====\n");

    printf("Threshold 1 = %.0f\n", 
           gBest[0] < gBest[1] ? gBest[0] : gBest[1]);

    printf("Threshold 2 = %.0f\n",
           gBest[0] > gBest[1] ? gBest[0] : gBest[1]);

    printf("Best Fitness = %.2f\n", gBestFitness);

    // Display segmented image
    displaySegmented();

    return 0;
}
