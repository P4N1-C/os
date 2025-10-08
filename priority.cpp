#include <bits/stdc++.h>
using namespace std;

struct process
{
    int id;
    int arrivalTime;
    int burstTime;
    int priority;
    int completionTime;
    int turnAroundTime;
    int waitTime;
};

int main()
{
    int n;
    cout << "Enter the number of processes -> ";
    cin >> n;
    vector<process> processes(n);
    for (int i = 0; i < n; i++)
    {
        processes[i].id = i + 1;
        cout << "Enter the Arrival Time, Burst Time and priority of the process -> ";
        cin >> processes[i].arrivalTime >> processes[i].burstTime >> processes[i].priority;
    }
    sort(processes.begin(), processes.end(), [](process &a, process &b)
         { return a.arrivalTime < b.arrivalTime; });
    int curr = 0;
    int i = 0;
    while (i < n)
    {
        if (curr < processes[i].arrivalTime)
        {
            curr = processes[i].arrivalTime;
        }
        int index = -1;
        for (int j = i; j < n; j++)
        {
            if (processes[j].arrivalTime <= curr)
            {
                if (index == -1 || processes[j].priority < processes[index].priority)
                {
                    index = j;
                }
            }
        }
        if (index != -1)
        {
            swap(processes[i], processes[index]);
            curr += processes[i].burstTime;
            processes[i].completionTime = curr;
            processes[i].turnAroundTime = processes[i].completionTime - processes[i].arrivalTime;
            processes[i].waitTime = processes[i].turnAroundTime - processes[i].burstTime;
        }
        else
        {
            curr++;
            continue;
        }
        i++;
    }
    cout << "ProcessID\tArrival Time\tBurst Time\tPriority\tCompletion Time\tTurnAround Time" << endl;
    for (auto p : processes)
    {
        cout << p.id << "\t\t" << p.arrivalTime << "\t\t" << p.burstTime << "\t\t" << p.priority << "\t\t" << p.completionTime << "\t\t" << p.turnAroundTime << endl;
    }

    cout << "Gantt Chart" << endl;
    for (auto p : processes)
    {
        for (int i = 0; i < p.burstTime; i++)
        {
            cout << " p" << p.id << " |";
        }
        cout << " " << p.completionTime << " |";
    }
    cout << endl;
    return 0;
}