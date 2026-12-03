
#include <stdio.h>
#include <math.h>

#define MAX 20
#define INF 999999

double graph[MAX][MAX];
double x[MAX], y[MAX];

double g[MAX], f[MAX], h[MAX];

int open[MAX], closed[MAX];
int parent[MAX];

int n;

// Calculate Euclidean distance and heuristic
double heuristic(int node, int goal, double speed)
{
    double dx = x[node] - x[goal];
    double dy = y[node] - y[goal];

    double distance = sqrt(dx * dx + dy * dy);

    return (distance / speed) * 60;
}

// Find node with minimum f value
int findBestNode()
{
    int best = -1;

    for (int i = 0; i < n; i++)
    {
        if (open[i] &&
            (best == -1 || f[i] < f[best]))
        {
            best = i;
        }
    }

    return best;
}

// Display OPEN and CLOSED lists
void displayLists()
{
    printf("\nOPEN LIST:\n");

    for (int i = 0; i < n; i++)
    {
        if (open[i])
        {
            printf("N%d [g=%.2f h=%.2f f=%.2f]\n",
                   i + 1, g[i], h[i], f[i]);
        }
    }

    printf("CLOSED LIST: ");

    for (int i = 0; i < n; i++)
    {
        if (closed[i])
            printf("N%d ", i + 1);
    }

    printf("\n");
}

// Display final path
void displayPath(int goal)
{
    int path[MAX];
    int count = 0;

    int current = goal;

    while (current != -1)
    {
        path[count++] = current;
        current = parent[current];
    }

    printf("\nOptimal Ambulance Route: ");

    for (int i = count - 1; i >= 0; i--)
    {
        printf("N%d", path[i] + 1);

        if (i > 0)
            printf(" -> ");
    }

    printf("\nMinimum Travel Time = %.2f minutes\n",
           g[goal]);
}

// A* Search
void astar(int source, int goal, double speed)
{
    // Initialize
    for (int i = 0; i < n; i++)
    {
        g[i] = INF;
        f[i] = INF;
        h[i] = heuristic(i, goal, speed);

        open[i] = 0;
        closed[i] = 0;
        parent[i] = -1;
    }

    g[source] = 0;
    f[source] = h[source];

    open[source] = 1;

    int iteration = 1;

    while (1)
    {
        // Find minimum f node
        int current = findBestNode();

        if (current == -1)
        {
            printf("\nNo route found!\n");
            return;
        }

        printf("\nIteration %d\n", iteration++);

        printf("Selected Node: N%d\n", current + 1);

        // Move from OPEN to CLOSED
        open[current] = 0;
        closed[current] = 1;

        // Check destination
        if (current == goal)
        {
            displayLists();

            printf("\nDestination Reached!\n");

            displayPath(goal);

            return;
        }

        // Explore neighbours
        for (int i = 0; i < n; i++)
        {
            if (graph[current][i] > 0)
            {
                double newG =
                    g[current] + graph[current][i];

                if (newG < g[i])
                {
                    g[i] = newG;

                    f[i] = g[i] + h[i];

                    parent[i] = current;

                    // Add or reopen node
                    open[i] = 1;
                    closed[i] = 0;
                }
            }
        }

        displayLists();
    }
}

int main()
{
    int edges;
    int u, v;
    int source, goal;

    double time, speed;

    // Number of nodes
    printf("Enter number of intersections: ");
    scanf("%d", &n);

    if (n < 1 || n > MAX)
    {
        printf("Invalid number of intersections!\n");
        return 0;
    }

    // Initialize graph
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            graph[i][j] = 0;
        }
    }

    // GPS coordinates
    printf("\nEnter GPS coordinates (x y) in km:\n");

    for (int i = 0; i < n; i++)
    {
        printf("Node N%d: ", i + 1);
        scanf("%lf %lf", &x[i], &y[i]);
    }

    // Maximum speed
    printf("\nEnter maximum ambulance speed (km/hour): ");
    scanf("%lf", &speed);

    if (speed <= 0)
    {
        printf("Invalid speed!\n");
        return 0;
    }

    // Number of roads
    printf("\nEnter number of roads: ");
    scanf("%d", &edges);

    // Road connections
    printf("\nEnter roads (node1 node2 travel_time):\n");

    for (int i = 0; i < edges; i++)
    {
        scanf("%d %d %lf", &u, &v, &time);

        if (u < 1 || u > n || v < 1 || v > n ||
            u == v || time <= 0)
        {
            printf("Invalid road!\n");
            return 0;
        }

        // Undirected graph
        graph[u - 1][v - 1] = time;
        graph[v - 1][u - 1] = time;
    }

    // Source and destination
    printf("\nEnter ambulance station (source): ");
    scanf("%d", &source);

    printf("Enter accident location (goal): ");
    scanf("%d", &goal);

    if (source < 1 || source > n ||
        goal < 1 || goal > n)
    {
        printf("Invalid source or destination!\n");
        return 0;
    }

    source--;
    goal--;

    // Run A* Search
    printf("\n========== A* SEARCH ==========\n");

    astar(source, goal, speed);

    return 0;
}
