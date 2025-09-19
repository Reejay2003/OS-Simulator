#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

struct Process {
    int id, burst, arrival, priority;
};

// ---------- First Come First Serve (FCFS) ----------
void fcfs(vector<Process> p) {
    cout << "\n--- FCFS Scheduling ---\n";
    int time = 0;
    for (auto &pr : p) {
        if (time < pr.arrival) time = pr.arrival;
        int wait = time - pr.arrival;
        time += pr.burst;
        cout << "Process " << pr.id << " Wait: " << wait
             << " Turnaround: " << wait + pr.burst << "\n";
    }
}

// ---------- Round Robin ----------
void roundRobin(vector<Process> p, int quantum) {
    cout << "\n--- Round Robin Scheduling ---\n";
    queue<Process> q;
    int time = 0, completed = 0;
    vector<int> remaining(p.size());
    vector<bool> inQueue(p.size(), false);

    for (int i = 0; i < p.size(); i++) remaining[i] = p[i].burst;

    while (completed < p.size()) {
        for (int i = 0; i < p.size(); i++) {
            if (p[i].arrival <= time && remaining[i] > 0 && !inQueue[i]) {
                q.push(p[i]);
                inQueue[i] = true;
            }
        }

        if (!q.empty()) {
            Process cur = q.front(); q.pop();
            int idx = cur.id - 1;
            inQueue[idx] = false;

            int run = min(quantum, remaining[idx]);
            remaining[idx] -= run;
            time += run;

            if (remaining[idx] == 0) {
                completed++;
                cout << "Process " << cur.id 
                     << " Completed at time " << time << "\n";
            } else {
                q.push(cur);
                inQueue[idx] = true;
            }
        } else time++;
    }
}

// ---------- Priority Scheduling ----------
void priorityScheduling(vector<Process> p) {
    cout << "\n--- Priority Scheduling ---\n";
    sort(p.begin(), p.end(), [](Process a, Process b) {
        return a.priority < b.priority; // Lower = higher priority
    });

    int time = 0;
    for (auto &pr : p) {
        if (time < pr.arrival) time = pr.arrival;
        int wait = time - pr.arrival;
        time += pr.burst;
        cout << "Process " << pr.id 
             << " (Priority " << pr.priority << ") Wait: " << wait
             << " Turnaround: " << wait + pr.burst << "\n";
    }
}

// ---------- Memory Allocation (First Fit) ----------
void firstFit(vector<int> blockSize, vector<int> processSize) {
    vector<int> allocation(processSize.size(), -1);

    for (int i = 0; i < processSize.size(); i++) {
        for (int j = 0; j < blockSize.size(); j++) {
            if (blockSize[j] >= processSize[i]) {
                allocation[i] = j;
                blockSize[j] -= processSize[i];
                break;
            }
        }
    }

    cout << "\n--- First Fit Allocation ---\n";
    for (int i = 0; i < processSize.size(); i++) {
        if (allocation[i] != -1)
            cout << "Process " << i+1 << " allocated to Block " 
                 << allocation[i]+1 << "\n";
        else
            cout << "Process " << i+1 << " Not Allocated\n";
    }
}

// ---------- Memory Allocation (Best Fit) ----------
void bestFit(vector<int> blockSize, vector<int> processSize) {
    vector<int> allocation(processSize.size(), -1);

    for (int i = 0; i < processSize.size(); i++) {
        int bestIdx = -1;
        for (int j = 0; j < blockSize.size(); j++) {
            if (blockSize[j] >= processSize[i]) {
                if (bestIdx == -1 || blockSize[j] < blockSize[bestIdx])
                    bestIdx = j;
            }
        }
        if (bestIdx != -1) {
            allocation[i] = bestIdx;
            blockSize[bestIdx] -= processSize[i];
        }
    }

    cout << "\n--- Best Fit Allocation ---\n";
    for (int i = 0; i < processSize.size(); i++) {
        if (allocation[i] != -1)
            cout << "Process " << i+1 << " allocated to Block " 
                 << allocation[i]+1 << "\n";
        else
            cout << "Process " << i+1 << " Not Allocated\n";
    }
}

int main() {
    // CPU Scheduling
    vector<Process> processes = {
        {1, 5, 0, 2}, {2, 3, 1, 1}, {3, 8, 2, 3}, {4, 6, 3, 2}
    };

    fcfs(processes);
    roundRobin(processes, 3);
    priorityScheduling(processes);

    // Memory Allocation
    vector<int> blockSize = {100, 500, 200, 300, 600};
    vector<int> processSize = {212, 417, 112, 426};

    firstFit(blockSize, processSize);
    bestFit(blockSize, processSize);

    return 0;
}
