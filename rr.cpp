#include <bits/stdc++.h>
using namespace std;

struct process
{
    int id;
    int arrivalTime;
    int burstTime;
    int completionTime;
    int turnAroundTime;
    int waitTime;
};

bool comp(process &a, process &b)
{
    return a.arrivalTime < b.arrivalTime; // sort by arrival time ascending
}

int main()
{
    int n;
    cout << "Enter the number of processes -> ";
    cin >> n;

    int tq;
    cout << "Enter the time quantum -> ";
    cin >> tq;

    vector<process> p(n);
    for (int i = 0; i < n; i++)
    {
        cout << "Enter arrival time and burst time for process " << i + 1 << " -> ";
        cin >> p[i].arrivalTime >> p[i].burstTime;
        p[i].id = i + 1;
    }

    sort(p.begin(), p.end(), comp);

    vector<int> remaining(n);
    for (int i = 0; i < n; i++)
        remaining[i] = p[i].burstTime;

    queue<int> q;
    vector<bool> inQueue(n, false);
    int completed = 0;
    int time = 0;

    // Enqueue first arriving processes
    for (int i = 0; i < n; i++)
    {
        if (p[i].arrivalTime <= time && !inQueue[i])
        {
            q.push(i);
            inQueue[i] = true;
        }
    }

    while (completed < n)
    {
        if (q.empty())
        {
            time++; // idle CPU time
            for (int i = 0; i < n; i++)
            {
                if (p[i].arrivalTime <= time && !inQueue[i] && remaining[i] > 0)
                {
                    q.push(i);
                    inQueue[i] = true;
                }
            }
            continue;
        }

        int idx = q.front();
        q.pop();

        int execTime = min(tq, remaining[idx]);
        time += execTime;
        remaining[idx] -= execTime;

        // enqueue newly arrived processes during this time
        for (int i = 0; i < n; i++)
        {
            if (p[i].arrivalTime <= time && !inQueue[i] && remaining[i] > 0)
            {
                q.push(i);
                inQueue[i] = true;
            }
        }

        if (remaining[idx] == 0)
        {
            completed++;
            p[idx].completionTime = time;
            p[idx].turnAroundTime = p[idx].completionTime - p[idx].arrivalTime;
            p[idx].waitTime = p[idx].turnAroundTime - p[idx].burstTime;
        }
        else
        {
            q.push(idx); // not finished, enqueue again
        }
    }

    cout << "\nID\tAT\tBT\tCT\tTAT\tWT\n";
    for (int i = 0; i < n; i++)
    {
        cout << p[i].id << "\t"
             << p[i].arrivalTime << "\t"
             << p[i].burstTime << "\t"
             << p[i].completionTime << "\t"
             << p[i].turnAroundTime << "\t"
             << p[i].waitTime << "\n";
    }

    return 0;
}
