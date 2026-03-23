#include <stdio.h>

#define MAX_NODES 20
#define INF 999

struct node
{
    unsigned dist[MAX_NODES];
    unsigned from[MAX_NODES];
} rt[MAX_NODES];

int main()
{
    int costmat[MAX_NODES][MAX_NODES];
    int nodes, i, j, k, count;

    printf("\nEnter the number of nodes: ");
    scanf("%d", &nodes);

    printf("\nEnter the cost matrix (use 999 for infinity):\n");
    for (i = 0; i < nodes; i++)
    {
        for (j = 0; j < nodes; j++)
        {
            scanf("%d", &costmat[i][j]);
            costmat[i][i] = 0;
            rt[i].dist[j] = costmat[i][j];
            rt[i].from[j] = j;
        }
    }

    do
    {
        count = 0;
        for (i = 0; i < nodes; i++)
        {
            for (j = 0; j < nodes; j++)
            {
                for (k = 0; k < nodes; k++)
                {
                    if (rt[i].dist[j] > costmat[i][k] + rt[k].dist[j])
                    {
                        rt[i].dist[j] = costmat[i][k] + rt[k].dist[j];
                        rt[i].from[j] = k;
                        count++;
                    }
                }
            }
        }
    } while (count != 0);

    // --- ONLY PRINTING THE FINAL SUMMARY TABLE ---
    printf("\n\n\n=========================================================");
    printf("\n|          FINAL GLOBAL DISTANCE SUMMARY TABLE          |");
    printf("\n=========================================================\n  ");

    // Print Header Row
    for (i = 0; i < nodes; i++)
        printf("   R%d", i + 1);
    printf("\n  +");
    for (i = 0; i < nodes; i++)
        printf("-----");

    for (i = 0; i < nodes; i++)
    {
        printf("\nR%d|", i + 1);
        for (j = 0; j < nodes; j++)
        {
            if (rt[i].dist[j] >= INF)
                printf(" INF ");
            else
                printf(" %3d ", rt[i].dist[j]);
        }
    }
    printf("\n  +");
    for (i = 0; i < nodes; i++)
        printf("-----");

    printf("\n\n");
    return 0;
}