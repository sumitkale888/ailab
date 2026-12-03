
#include <stdio.h>
#define LOCATION 10
#define VEHICLE 5

int capacity[VEHICLE] = {100, 150, 120, 100, 130};

int weight[LOCATION] = {
    30, 40, 50, 20, 60,
    25, 35, 45, 30, 40};

int starttime[LOCATION] = {
    9, 10, 13, 14, 9,
    11, 13, 15, 10, 14};
int endtime[LOCATION] = {
    11, 12, 15, 16, 11,
    13, 15, 17, 12, 16};
int vstart[VEHICLE] = {
    9, 10, 13, 14, 9};

int vend[VEHICLE] = {
    17, 17, 17, 17, 17};

int assignment[LOCATION];
int currentload[VEHICLE];

int isvalid(int location, int vehicle)
{
    if (currentload[vehicle] + weight[vehicle] > capacity[vehicle])
    {
        return 0;
    }
    if (starttime[location] < vstart[vehicle] || endtime[location] > vend[vehicle])
    {
        return 0;
    }
    return 1;
}

int backtrack(int location)
{
    if (location == LOCATION)
    {
        return 1;
    }

    for (int v = 0; v < 5; v++)
    {
        if (isvalid(location, v))
        {
            assignment[location] = v;
            currentload[v] += weight[location];

            if (backtrack(location + 1))
            {
                return 1;
            }
            currentload[v] -= weight[location];
            assignment[location] = -1;
        }
    }
    return 1;
}

int main()
{
    for (int i = 0; i < LOCATION; i++)
    {
        assignment[i] = -1;
    }
    for (int i = 0; i < VEHICLE; i++)
    {
        currentload[i] = 0;
    }
    if (backtrack(0))
    {
        printf("location assignemet is gevn \n");
        for (int i = 0; i < LOCATION; i++)
        {
            printf("location l%d:->vehicle v%d\n", i + 1, assignment[i + 1]);
        }

        printf("vehicle load details  \n");
        for (int i = 0; i < VEHICLE; i++)
        {
            printf("vehicle v%d: %d / %d kg\n", i + 1, currentload[i], capacity[i]);
        }
    }
    else
    {
        printf("no assignmet ");
    }
    return 0;
}