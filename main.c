#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

typedef struct {
    char start;
    char end;
    int weight;
} Edge;

typedef struct {
    int* parent;
    int* rank;
    int size;
} DSU;

DSU* createDSU(int n){
    DSU* dsu = (DSU*)malloc(sizeof(DSU));
    dsu->parent = (int*)malloc(n * sizeof(int));
    dsu->rank = (int*)malloc(n * sizeof(int));
    dsu->size = n;

    for (int i = 0; i < n; i++){
        dsu->parent[i] = i;
        dsu->rank[i] = 0;
    }

    return dsu;
}

void freeDSU(DSU* dsu){
    free(dsu->parent);
    free(dsu->rank);
    free(dsu);
}

int find(DSU* dsu, int x){
    if (dsu->parent[x] != x){
        dsu->parent[x] = find(dsu, dsu->parent[x]);
    }
    return dsu->parent[x];
}

void unionSets(DSU* dsu, int x, int y){
    int rootX = find(dsu, x);
    int rootY = find(dsu, y);

    if (rootX != rootY){
        if (dsu->rank[rootX] < dsu->rank[rootY]){
            dsu->parent[rootX] = rootY;
        }
        else if (dsu->rank[rootX] > dsu->rank[rootY]){
            dsu->parent[rootY] = rootX;
        }
        else {
            dsu->parent[rootY] = rootX;
            dsu->rank[rootX]++;
        }
    }
}

int arr_realloc(Edge** arr, int* size){
    int new_size = (*size) * 2;
    Edge* new_arr = (Edge*)realloc(*arr, new_size * sizeof(Edge));

    if (new_arr == NULL){
        printf("Ошибка выделения памяти\n");
        return 1;
    }

    *arr = new_arr;
    *size = new_size;
    return 0;
}

void sort(Edge* arr, int edge_count){
    for (int i = 0; i < edge_count - 1; i++){
        for (int j = 0; j < edge_count - i - 1; j++){
            if (arr[j].weight > arr[j + 1].weight){
                Edge temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void kruskal(Edge* graph, int edge_count){
    int k = 0;

    if (edge_count == 0){
        printf("0\n");
        return;
    }
    sort(graph, edge_count);
    DSU* dsu = createDSU(256);

    for (int i = 0; i < edge_count; i++){
        int u = (unsigned char)graph[i].start;
        int v = (unsigned char)graph[i].end;

        if (find(dsu, u) != find(dsu, v)) {
            unionSets(dsu, u, v);
            k += graph[i].weight;
        }
    }

    printf("\n%d\n", k);
    freeDSU(dsu);
}

int main(){
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    int size = 100;
    Edge* graph = (Edge*)malloc(size * sizeof(Edge));
    Edge edge;
    int edge_count = 0;
    char a;
    char b;
    int weight;

    while (1){
        printf("\n-------------------------------\n");
        printf("1. Добавить ребро\n");
        printf("2. Применить алгоритм Краскала\n");
        printf("3. Выйти\n");
        printf("-------------------------------\n");
        int choice;
        if (scanf("%d", &choice) != 1){
            printf("Неверный ввод\n");
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            continue;
        }

        switch (choice){
        case 1:
            if (edge_count >= size){
                if (arr_realloc(&graph, &size) == 1){
                    break;
                }
            }

            printf("Введите первую вершину: ");
            scanf(" %c", &a);
            printf("Введите вторую вершину: ");
            scanf(" %c", &b);
            printf("Введите вес ребра: ");
            if (scanf("%d", &weight) != 1){
                printf("Неверный ввод\n");
                int c;
                while ((c = getchar()) != '\n' && c != EOF);
                continue;
            }
            edge.start = a;
            edge.end = b;
            edge.weight = weight;
            graph[edge_count] = edge;
            edge_count++;
            break;

        case 2:
            kruskal(graph, edge_count);
            break;

        case 3:
            free(graph);
            return 0;

        default:
            printf("Неверный ввод\n");
        }
    }

    free(graph);
    return 0;
}