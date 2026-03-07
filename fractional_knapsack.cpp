#include <iostream>
using namespace std;

struct Item {
    int weight;
    int profit;
    float ratio;
};

int main() {
    int n;
    float capacity, totalProfit = 0;

    cout << "Enter number of items: ";
    cin >> n;

    Item item[20];

    for (int i = 0; i < n; i++) {
        cout << "Enter weight and profit of item " << i + 1 << ": ";
        cin >> item[i].weight >> item[i].profit;
        item[i].ratio = (float)item[i].profit / item[i].weight;
    }

    cout << "Enter knapsack capacity: ";
    cin >> capacity;

    // Sort items by profit/weight ratio (descending)
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (item[i].ratio < item[j].ratio) {
                Item temp = item[i];
                item[i] = item[j];
                item[j] = temp;
            }
        }
    }

    cout << "\nItems selected:\n";
    for (int i = 0; i < n; i++) {
        if (capacity >= item[i].weight) {
            capacity -= item[i].weight;
            totalProfit += item[i].profit;
            cout << "Item " << i + 1 << " taken fully\n";
        } else {
            totalProfit += item[i].ratio * capacity;
            cout << "Item " << i + 1 << " taken fractionally\n";
            break;
        }
    }

    cout << "\nMaximum profit = " << totalProfit << endl;

    return 0;
}

