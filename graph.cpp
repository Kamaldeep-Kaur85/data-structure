#include <stdio.h>

int graph[20][20], visited[20];
int n;   // number of vertices

// Function to create graph
void createGraph() {
    int i, j;
    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            scanf("%d", &graph[i][j]);
        } }}

// Display adjacency matrix
void displayGraph() {
    int i, j;
    printf("Adjacency Matrix:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }}

// Add edge
void addEdge() {
    int u, v;
    printf("Enter source and destination: ");
    scanf("%d %d", &u, &v);
    graph[u][v] = 1;
    graph[v][u] = 1;   // for undirected graph
    printf("Edge added.\n");
}

// Remove edge
void removeEdge() {
    int u, v;
    printf("Enter source and destination: ");
    scanf("%d %d", &u, &v);
    graph[u][v] = 0;
    graph[v][u] = 0;
    printf("Edge removed.\n");
}

// BFS traversal
void BFS(int start) {
    int queue[20], front = 0, rear = 0;
    int i;

    for (i = 0; i < n; i++)
        visited[i] = 0;

    visited[start] = 1;
    queue[rear++] = start;

    printf("BFS Traversal: ");
    while (front < rear) {
        int current = queue[front++];
        printf("%d ", current);

        for (i = 0; i < n; i++) {
            if (graph[current][i] == 1 && visited[i] == 0) {
                visited[i] = 1;
                queue[rear++] = i;
            } }}
    printf("\n");
}

// DFS traversal
void DFS(int v) {
    int i;
    visited[v] = 1;
    printf("%d ", v);

    for (i = 0; i < n; i++) {
        if (graph[v][i] == 1 && visited[i] == 0) {
            DFS(i);
        }
    }}

// Degree of vertex
void degreeVertex() {
    int v, degree = 0, i;
    printf("Enter vertex (0-based index): ");
    scanf("%d", &v);

    for (i = 0; i < n; i++) {
        if (graph[v][i] == 1)
            degree++;
    }
    printf("Degree of vertex %d = %d\n", v, degree);
}

int main() {
    int choice, start;

    while (1) {
        printf("\n1. Create Graph\n");
        printf("2. Display Adjacency Matrix\n");
        printf("3. Add Edge\n");
        printf("4. Remove Edge\n");
        printf("5. BFS Traversal\n");
        printf("6. DFS Traversal\n");
        printf("7. Degree of a Vertex\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                createGraph();
                break;
            case 2:
                displayGraph();
                break;
            case 3:
                addEdge();
                break;
            case 4:
                removeEdge();
                break;
            case 5:
                printf("Enter starting vertex for BFS: ");
                scanf("%d", &start);
                BFS(start);
                break;
            case 6:
                for (int i = 0; i < n; i++)
                    visited[i] = 0;
                printf("Enter starting vertex for DFS: ");
                scanf("%d", &start);
                printf("DFS Traversal: ");
                DFS(start);
                printf("\n");
                break;
            case 7:
                degreeVertex();
                break;
            case 8:
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
}
