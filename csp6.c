
#include <stdio.h>

#define MAX 20
#define INF 999999

int graph[MAX][MAX];
int h[MAX];

int g[MAX];
int f[MAX];
int parent[MAX];

int open[MAX];
int closed[MAX];

int n;

// Find node with minimum f value
int findBestNode()
{
    int best = -1;

    for (int i = 0; i < n; i++)
    {
        if (open[i] && (best == -1 || f[i] < f[best]))
        {
            best = i;
        }
    }

    return best;
}

// Display OPEN and CLOSED lists
void displayLists()
{
    printf("\nOPEN LIST: ");

    for (int i = 0; i < n; i++)
    {
        if (open[i])
        {
            printf("[L%d: g=%d h=%d f=%d] ",
                   i + 1, g[i], h[i], f[i]);
        }
    }

    printf("\nCLOSED LIST: ");

    for (int i = 0; i < n; i++)
    {
        if (closed[i])
        {
            printf("[L%d] ", i + 1);
        }
    }

    printf("\n");
}

// Print final route
void printPath(int goal)
{
    int path[MAX];
    int count = 0;

    int current = goal;

    while (current != -1)
    {
        path[count++] = current;
        current = parent[current];
    }

    printf("\nOptimal Route: ");

    for (int i = count - 1; i >= 0; i--)
    {
        printf("L%d", path[i] + 1);

        if (i > 0)
            printf(" -> ");
    }

    printf("\nMinimum Distance = %d\n", g[goal]);
}

// A* Search
void astar(int source, int destination)
{
    // Initialize
    for (int i = 0; i < n; i++)
    {
        g[i] = INF;
        f[i] = INF;
        parent[i] = -1;
        open[i] = 0;
        closed[i] = 0;
    }

    g[source] = 0;
    f[source] = h[source];
    open[source] = 1;

    int iteration = 1;

    while (1)
    {
        // Select minimum f node
        int current = findBestNode();

        if (current == -1)
        {
            printf("\nNo route found!\n");
            return;
        }

        printf("\nIteration %d\n", iteration++);

        printf("Selected Location: L%d\n", current + 1);

        // Move from OPEN to CLOSED
        open[current] = 0;
        closed[current] = 1;

        // Goal reached
        if (current == destination)
        {
            displayLists();
            printf("\nDestination reached!\n");
            printPath(destination);
            return;
        }

        // Explore neighbours
        for (int i = 0; i < n; i++)
        {
            if (graph[current][i] > 0)
            {
                int newG = g[current] + graph[current][i];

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
    int source, destination;

    printf("Enter number of locations: ");
    scanf("%d", &n);

    if (n < 1 || n > MAX)
    {
        printf("Invalid number of locations!\n");
        return 0;
    }

    // Input road distances
    printf("\nEnter road distance matrix (%d x %d):\n", n, n);
    printf("Enter 0 if no direct road exists.\n");

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            scanf("%d", &graph[i][j]);

            if (graph[i][j] < 0)
            {
                printf("Invalid negative distance!\n");
                return 0;
            }
        }
    }

    // Input heuristic values
    printf("\nEnter heuristic values for each location:\n");

    for (int i = 0; i < n; i++)
    {
        printf("h(L%d): ", i + 1);
        scanf("%d", &h[i]);

        if (h[i] < 0)
        {
            printf("Invalid heuristic value!\n");
            return 0;
        }
    }

    // Input source and destination
    printf("\nEnter source location (1 to %d): ", n);
    scanf("%d", &source);

    printf("Enter destination location (1 to %d): ", n);
    scanf("%d", &destination);

    if (source < 1 || source > n ||
        destination < 1 || destination > n)
    {
        printf("Invalid source or destination!\n");
        return 0;
    }

    // Convert to zero-based indexing
    source--;
    destination--;

    if (h[destination] != 0)
    {
        printf("Goal heuristic should be 0!\n");
        return 0;
    }

    // Run A*
    astar(source, destination);

    return 0;
}






// #include <stdio.h>
// #include <stdlib.h>

// #define MAX 20
// #define INF 999999

// int grid[MAX][MAX];
// int g[MAX][MAX];
// int f[MAX][MAX];
// int closed[MAX][MAX];

// int parentX[MAX][MAX];
// int parentY[MAX][MAX];

// int rows, cols;

// // Check valid position
// int isValid(int x, int y)
// {
//     return x >= 0 && x < rows &&
//            y >= 0 && y < cols &&
//            grid[x][y] == 0 &&
//            !closed[x][y];
// }

// // Manhattan distance
// int heuristic(int x, int y, int gx, int gy)
// {
//     int dx = x - gx;
//     int dy = y - gy;

//     if (dx < 0) dx = -dx;
//     if (dy < 0) dy = -dy;

//     return dx + dy;
// }

// // Find minimum f value in OPEN list
// void findBest(int openX[], int openY[],
//               int count, int *index)
// {
//     *index = 0;

//     for (int i = 1; i < count; i++)
//     {
//         if (f[openX[i]][openY[i]] <
//             f[openX[*index]][openY[*index]])
//         {
//             *index = i;
//         }
//     }
// }

// // Display OPEN and CLOSED lists
// void displayLists(int openX[], int openY[], int count)
// {
//     printf("\nOPEN LIST:\n");

//     for (int i = 0; i < count; i++)
//     {
//         int x = openX[i];
//         int y = openY[i];

//         printf("(%d,%d) g=%d h=%d f=%d\n",
//                x, y, g[x][y],
//                f[x][y] - g[x][y],
//                f[x][y]);
//     }

//     printf("CLOSED LIST:\n");

//     for (int i = 0; i < rows; i++)
//     {
//         for (int j = 0; j < cols; j++)
//         {
//             if (closed[i][j])
//                 printf("(%d,%d) ", i, j);
//         }
//     }

//     printf("\n");
// }

// // Display final path
// void displayPath(int sx, int sy, int gx, int gy)
// {
//     int pathX[MAX * MAX];
//     int pathY[MAX * MAX];

//     int count = 0;

//     int x = gx;
//     int y = gy;

//     while (x != -1 && y != -1)
//     {
//         pathX[count] = x;
//         pathY[count] = y;
//         count++;

//         if (x == sx && y == sy)
//             break;

//         int px = parentX[x][y];
//         int py = parentY[x][y];

//         x = px;
//         y = py;
//     }

//     printf("\nOptimal Path:\n");

//     for (int i = count - 1; i >= 0; i--)
//     {
//         printf("(%d,%d) ", pathX[i], pathY[i]);
//     }

//     printf("\nMinimum Steps = %d\n",
//            g[gx][gy]);
// }

// // A* Search
// void astar(int sx, int sy, int gx, int gy)
// {
//     int openX[MAX * MAX];
//     int openY[MAX * MAX];

//     int count = 0;
//     int iteration = 1;

//     // Initialize
//     for (int i = 0; i < rows; i++)
//     {
//         for (int j = 0; j < cols; j++)
//         {
//             g[i][j] = INF;
//             f[i][j] = INF;
//             closed[i][j] = 0;

//             parentX[i][j] = -1;
//             parentY[i][j] = -1;
//         }
//     }

//     // Add starting position
//     g[sx][sy] = 0;

//     f[sx][sy] = heuristic(sx, sy, gx, gy);

//     openX[count] = sx;
//     openY[count] = sy;
//     count++;

//     // Movement directions
//     int dx[] = {-1, 1, 0, 0};
//     int dy[] = {0, 0, -1, 1};

//     while (count > 0)
//     {
//         int bestIndex;

//         findBest(openX, openY, count, &bestIndex);

//         int x = openX[bestIndex];
//         int y = openY[bestIndex];

//         // Remove selected node from OPEN
//         count--;

//         openX[bestIndex] = openX[count];
//         openY[bestIndex] = openY[count];

//         closed[x][y] = 1;

//         printf("\nIteration %d", iteration++);
//         printf("\nSelected: (%d,%d)\n", x, y);

//         // Goal reached
//         if (x == gx && y == gy)
//         {
//             displayLists(openX, openY, count);

//             printf("\nGoal Reached!\n");

//             displayPath(sx, sy, gx, gy);

//             return;
//         }

//         // Explore neighbours
//         for (int k = 0; k < 4; k++)
//         {
//             int nx = x + dx[k];
//             int ny = y + dy[k];

//             if (isValid(nx, ny))
//             {
//                 int newG = g[x][y] + 1;

//                 if (newG < g[nx][ny])
//                 {
//                     g[nx][ny] = newG;

//                     f[nx][ny] =
//                         newG + heuristic(nx, ny, gx, gy);

//                     parentX[nx][ny] = x;
//                     parentY[nx][ny] = y;

//                     int found = 0;

//                     for (int i = 0; i < count; i++)
//                     {
//                         if (openX[i] == nx &&
//                             openY[i] == ny)
//                         {
//                             found = 1;
//                             break;
//                         }
//                     }

//                     if (!found)
//                     {
//                         openX[count] = nx;
//                         openY[count] = ny;
//                         count++;
//                     }
//                 }
//             }
//         }

//         displayLists(openX, openY, count);
//     }

//     printf("\nNo collision-free path found!\n");
// }

// int main()
// {
//     int sx, sy, gx, gy;

//     printf("Enter number of rows and columns: ");
//     scanf("%d %d", &rows, &cols);

//     if (rows < 1 || rows > MAX ||
//         cols < 1 || cols > MAX ||
//         rows * cols > MAX * MAX)
//     {
//         printf("Invalid grid size!\n");
//         return 0;
//     }

//     printf("\nEnter grid (0 = Free, 1 = Obstacle):\n");

//     for (int i = 0; i < rows; i++)
//     {
//         for (int j = 0; j < cols; j++)
//         {
//             scanf("%d", &grid[i][j]);

//             if (grid[i][j] != 0 && grid[i][j] != 1)
//             {
//                 printf("Invalid grid value!\n");
//                 return 0;
//             }
//         }
//     }

//     printf("\nEnter starting position (row col): ");
//     scanf("%d %d", &sx, &sy);

//     printf("Enter goal position (row col): ");
//     scanf("%d %d", &gx, &gy);

//     if (sx < 0 || sx >= rows ||
//         sy < 0 || sy >= cols ||
//         gx < 0 || gx >= rows ||
//         gy < 0 || gy >= cols ||
//         grid[sx][sy] == 1 || grid[gx][gy] == 1)
//     {
//         printf("Invalid start or goal position!\n");
//         return 0;
//     }

//     // Run A* Search
//     astar(sx, sy, gx, gy);

//     return 0;
// }
