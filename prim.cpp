#include <iostream>
using namespace std;
#define INF 999
// Prim's Algorithm
void prims(int cost[10][10], int n) {
    int visited[10] = {0};
    int minCost = 0;

    visited[1] = 1;   // Start from vertex 1

    cout << "\nEdges in Minimum Spanning Tree:\n";

    for (int count = 1; count < n; count++) {
        int min = INF;
        int u = 0, v = 0;

        for (int i = 1; i <= n; i++) {
            if (visited[i]) {
                for (int j = 1; j <= n; j++) {
                    if (!visited[j] && cost[i][j] < min) {
                        min = cost[i][j];
                        u = i;
                        v = j;
                    }}   }
        }
        cout << u << " - " << v << " : " << min << endl;
        minCost += min;
        visited[v] = 1;
    }

    cout << "\nTotal cost of Minimum Spanning Tree = " << minCost << endl;
}
int main() {
    int n;
    int cost[10][10];

    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "Enter adjacency matrix (Enter 0 if no edge):\n";
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> cost[i][j];
            if (cost[i][j] == 0)
                cost[i][j] = INF;
        }
    }
    prims(cost, n);
    return 0;
}
