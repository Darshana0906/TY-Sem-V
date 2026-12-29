#include "graph.h"
#include <stdio.h>  
#include <stdlib.h>

void print_graph(){
    int graph[5][5] = {
        {0, 1, 0, 0, 1},
        {1, 0, 1, 1, 0},
        {0, 1, 0, 1, 0},
        {0, 1, 1, 0, 1},
        {1, 0, 0, 1, 0}
    };

    printf("\nGraph (Adjacency Matrix):\n");
    for(int i=0; i<5; i++){
        for(int j=0; j<5; j++){
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }
    return;
}