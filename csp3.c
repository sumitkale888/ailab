
#include <stdio.h>

#define MAX 20

int graph[MAX][MAX];
int n;

// BFS
void BFS(int source, int destination)
{
    int visited[MAX] = {0};
    int parent[MAX];

    int queue[MAX];
    int front = 0, rear = 0;

    int count = 0;

    for (int i = 0; i < n; i++)
        parent[i] = -1;

    queue[rear++] = source;
    visited[source] = 1;

    printf("\nBFS Visited Buildings: ");

    while (front < rear)
    {
        int current = queue[front++];

        printf("B%d ", current + 1);
        count++;

        if (current == destination)
            break;

        for (int i = 0; i < n; i++)
        {
            if (graph[current][i] == 1 &&
                !visited[i])
            {
                visited[i] = 1;
                parent[i] = current;

                queue[rear++] = i;
            }
        }
    }

    if (!visited[destination])
    {
        printf("\nNo evacuation route found using BFS!\n");
    }
    else
    {
        int path[MAX];
        int size = 0;

        int current = destination;

        while (current != -1)
        {
            path[size++] = current;
            current = parent[current];
        }

        printf("\nBFS Evacuation Path: ");

        for (int i = size - 1; i >= 0; i--)
        {
            printf("B%d ", path[i] + 1);
        }

        printf("\nBFS Path Length = %d edges\n", size - 1);
    }

    printf("BFS Nodes Explored = %d\n", count);
}

// DFS recursive function
void DFSUtil(int current, int destination,
             int visited[], int parent[],
             int *count, int *found)
{
    visited[current] = 1;
    (*count)++;

    printf("B%d ", current + 1);

    if (current == destination)
    {
        *found = 1;
        return;
    }

    for (int i = 0; i < n; i++)
    {
        if (graph[current][i] == 1 &&
            !visited[i])
        {
            parent[i] = current;

            DFSUtil(i, destination, visited,
                    parent, count, found);

            if (*found)
                return;
        }
    }
}

// DFS
void DFS(int source, int destination)
{
    int visited[MAX] = {0};
    int parent[MAX];

    int count = 0;
    int found = 0;

    for (int i = 0; i < n; i++)
        parent[i] = -1;

    printf("\nDFS Visited Buildings: ");

    DFSUtil(source, destination, visited,
            parent, &count, &found);

    if (!found)
    {
        printf("\nNo evacuation route found using DFS!\n");
    }
    else
    {
        int path[MAX];
        int size = 0;

        int current = destination;

        while (current != -1)
        {
            path[size++] = current;
            current = parent[current];
        }

        printf("\nDFS Evacuation Path: ");

        for (int i = size - 1; i >= 0; i--)
        {
            printf("B%d ", path[i] + 1);
        }

        printf("\nDFS Path Length = %d edges\n", size - 1);
    }

    printf("DFS Nodes Explored = %d\n", count);
}

int main()
{
    int source, destination;

    printf("Enter number of campus buildings: ");
    scanf("%d", &n);

    if (n < 1 || n > MAX)
    {
        printf("Invalid number of buildings!\n");
        return 0;
    }

    printf("\nEnter adjacency matrix (%d x %d):\n", n, n);
    printf("1 = Corridor exists, 0 = No corridor\n");

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            scanf("%d", &graph[i][j]);
        }
    }

    printf("\nEnter source building (1-%d): ", n);
    scanf("%d", &source);

    printf("Enter safe assembly building (1-%d): ", n);
    scanf("%d", &destination);

    if (source < 1 || source > n ||
        destination < 1 || destination > n)
    {
        printf("Invalid building number!\n");
        return 0;
    }

    source--;
    destination--;

    printf("\n========== BFS ==========\n");
    BFS(source, destination);

    printf("\n========== DFS ==========\n");
    DFS(source, destination);

    return 0;
}
