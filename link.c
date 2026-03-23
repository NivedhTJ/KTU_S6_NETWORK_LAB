#include <stdio.h>
#include <stdbool.h>

#define INF 999

void printPath(int parent[], int j)
{
    if (parent[j] == -1)
    {
        printf("%d", j);
        return;
    }
    printPath(parent, parent[j]);
    printf(" -> %d", j);
}

int main()
{
    int n, start;
    printf("Enter number of nodes: ");
    scanf("%d", &n);

    int cost[n][n], dist[n], parent[n];
    bool visited[n];

    printf("Enter cost matrix (999 for INF):\n");
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            scanf("%d", &cost[i][j]);
        dist[i] = INF;
        visited[i] = false;
        parent[i] = -1;
    }

    printf("Enter starting node: ");
    scanf("%d", &start);
    dist[start] = 0;

    for (int count = 0; count < n - 1; count++)
    {
        int u = -1, min = INF;

        // Find the unvisited node with the smallest distance
        for (int i = 0; i < n; i++)
        {
            if (!visited[i] && dist[i] < min)
            {
                min = dist[i];
                u = i;
            }
        }

        if (u == -1)
            break;
        visited[u] = true;

        // Relaxation step
        for (int v = 0; v < n; v++)
        {
            if (!visited[v] && cost[u][v] != INF && dist[u] + cost[u][v] < dist[v])
            {
                dist[v] = dist[u] + cost[u][v];
                parent[v] = u;
            }
        }
    }

    printf("\nDest | Cost | Path\n-------------------\n");
    for (int i = 0; i < n; i++)
    {
        printf("%-4d | ", i);
        if (dist[i] == INF)
            printf("INF  | No Path\n");
        else
        {
            printf("%-4d | ", dist[i]);
            printPath(parent, i);
            printf("\n");
        }
    }
    return 0;
}
