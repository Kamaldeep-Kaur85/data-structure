#include <iostream>
using namespace std;

struct Job {
    int id;
    int deadline;
    int profit;
};

int main() {
    int n;
    cout << "Enter number of jobs: ";
    cin >> n;
    Job job[20];
    for (int i = 0; i < n; i++) {
        cout << "Enter job id, deadline and profit: ";
        cin >> job[i].id >> job[i].deadline >> job[i].profit;
    }
    // Sort jobs by profit (descending)
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (job[i].profit < job[j].profit) {
                Job temp = job[i];
                job[i] = job[j];
                job[j] = temp;
            }}}
    int maxDeadline = 0;
    for (int i = 0; i < n; i++) {
        if (job[i].deadline > maxDeadline)
            maxDeadline = job[i].deadline;
    }

    int slot[20];
    for (int i = 0; i < maxDeadline; i++)
        slot[i] = -1;

    int totalProfit = 0;

    for (int i = 0; i < n; i++) {
        for (int j = job[i].deadline - 1; j >= 0; j--) {
            if (slot[j] == -1) {
                slot[j] = job[i].id;
                totalProfit += job[i].profit;
                break;
            }
        }
    }
    cout << "\nJob sequence: ";
    for (int i = 0; i < maxDeadline; i++) {
        if (slot[i] != -1)
            cout << "J" << slot[i] << " ";
    }
    cout << "\nTotal Profit = " << totalProfit << endl;

    return 0;
}

