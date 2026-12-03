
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

    for (int i = 0; i < n; i++)
        parent[i] = -1;

    queue[rear++] = source;
    visited[source] = 1;

    printf("\nBFS Visited Junctions: ");

    while (front < rear)
    {
        int current = queue[front++];

        printf("J%d ", current + 1);

        if (current == destination)
            break;

        for (int i = 0; i < n; i++)
        {
            if (graph[current][i] == 1 && !visited[i])
            {
                visited[i] = 1;
                parent[i] = current;
                queue[rear++] = i;
            }
        }
    }

    if (!visited[destination])
    {
        printf("\nNo path exists using BFS!\n");
    }
    else
    {
        int path[MAX];
        int count = 0;

        int current = destination;

        while (current != -1)
        {
            path[count++] = current;
            current = parent[current];
        }

        printf("\nBFS Path: ");

        for (int i = count - 1; i >= 0; i--)
        {
            printf("J%d ", path[i] + 1);
        }

        printf("\n");
    }

    printf("Unreachable Junctions: ");

    for (int i = 0; i < n; i++)
    {
        if (!visited[i])
            printf("J%d ", i + 1);
    }

    printf("\n");
}

// DFS recursive function
void DFSUtil(int current, int visited[],
             int parent[], int destination, int *found)
{
    visited[current] = 1;

    printf("J%d ", current + 1);

    if (current == destination)
    {
        *found = 1;
        return;
    }

    for (int i = 0; i < n; i++)
    {
        if (graph[current][i] == 1 && !visited[i])
        {
            parent[i] = current;

            DFSUtil(i, visited, parent,
                    destination, found);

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

    int found = 0;

    for (int i = 0; i < n; i++)
        parent[i] = -1;

    printf("\nDFS Visited Junctions: ");

    DFSUtil(source, visited, parent,
            destination, &found);

    if (!found)
    {
        printf("\nNo path exists using DFS!\n");
    }
    else
    {
        int path[MAX];
        int count = 0;

        int current = destination;

        while (current != -1)
        {
            path[count++] = current;
            current = parent[current];
        }

        printf("\nDFS Path: ");

        for (int i = count - 1; i >= 0; i--)
        {
            printf("J%d ", path[i] + 1);
        }

        printf("\n");
    }

    printf("Unreachable Junctions: ");

    for (int i = 0; i < n; i++)
    {
        if (!visited[i])
            printf("J%d ", i + 1);
    }

    printf("\n");
}

int main()
{
    int source, destination;

    printf("Enter number of junctions: ");
    scanf("%d", &n);

    if (n < 1 || n > MAX)
    {
        printf("Invalid number of junctions!\n");
        return 0;
    }

    printf("\nEnter adjacency matrix (%d x %d):\n", n, n);
    printf("1 = Pipeline exists, 0 = No pipeline\n");

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            scanf("%d", &graph[i][j]);
        }
    }

    printf("\nEnter source reservoir junction (1-%d): ", n);
    scanf("%d", &source);

    printf("Enter target junction (1-%d): ", n);
    scanf("%d", &destination);

    if (source < 1 || source > n ||
        destination < 1 || destination > n)
    {
        printf("Invalid junction number!\n");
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
