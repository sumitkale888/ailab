
#include <stdio.h>

#define LOCATION 10
#define VEHICLE 5

int capacity[VEHICLE];
int weight[LOCATION];

int starttime[LOCATION];
int endtime[LOCATION];

int vstart[VEHICLE];
int vend[VEHICLE];

int assignment[LOCATION];
int currentload[VEHICLE];

// Check constraints
int isvalid(int location, int vehicle)
{
    // Capacity constraint
    if (currentload[vehicle] + weight[location] > capacity[vehicle])
    {
        return 0;
    }

    // Time constraint
    if (starttime[location] < vstart[vehicle] ||
        endtime[location] > vend[vehicle])
    {
        return 0;
    }

    return 1;
}

// Backtracking function
int backtrack(int location)
{
    // All locations assigned
    if (location == LOCATION)
    {
        return 1;
    }

    // Try all vehicles
    for (int v = 0; v < VEHICLE; v++)
    {
        if (isvalid(location, v))
        {
            assignment[location] = v;

            currentload[v] += weight[location];

            if (backtrack(location + 1))
            {
                return 1;
            }

            // Backtracking
            currentload[v] -= weight[location];
            assignment[location] = -1;
        }
    }

    return 0;
}

int main()
{
    // Input vehicle capacities
    printf("Enter capacity of 5 vehicles:\n");

    for (int i = 0; i < VEHICLE; i++)
    {
        printf("Vehicle V%d capacity: ", i + 1);
        scanf("%d", &capacity[i]);
    }

    // Input location weights
    printf("\nEnter weight of 10 locations:\n");

    for (int i = 0; i < LOCATION; i++)
    {
        printf("Location L%d weight: ", i + 1);
        scanf("%d", &weight[i]);
    }

    // Input location time windows
    printf("\nEnter delivery time windows:\n");

    for (int i = 0; i < LOCATION; i++)
    {
        printf("Location L%d start time: ", i + 1);
        scanf("%d", &starttime[i]);

        printf("Location L%d end time: ", i + 1);
        scanf("%d", &endtime[i]);
    }

    // Input vehicle availability
    printf("\nEnter vehicle availability time:\n");

    for (int i = 0; i < VEHICLE; i++)
    {
        printf("Vehicle V%d start time: ", i + 1);
        scanf("%d", &vstart[i]);

        printf("Vehicle V%d end time: ", i + 1);
        scanf("%d", &vend[i]);
    }

    // Initialize arrays
    for (int i = 0; i < LOCATION; i++)
    {
        assignment[i] = -1;
    }

    for (int i = 0; i < VEHICLE; i++)
    {
        currentload[i] = 0;
    }

    // Apply CSP using backtracking
    if (backtrack(0))
    {
        printf("\nLocation Assignment Successful!\n");

        for (int i = 0; i < LOCATION; i++)
        {
            printf("Location L%d -> Vehicle V%d\n",
                   i + 1, assignment[i] + 1);
        }

        printf("\nVehicle Load Details:\n");

        for (int i = 0; i < VEHICLE; i++)
        {
            printf("Vehicle V%d: %d / %d kg\n",
                   i + 1, currentload[i], capacity[i]);
        }
    }
    else
    {
        printf("\nNo valid assignment possible!\n");
    }

    return 0;
}
