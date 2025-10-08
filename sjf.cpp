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

int main()
{
    int n;
    cout << "Enter the number of processes -> ";
    cin >> n;

    vector<process> processes(n);
    for (int i = 0; i < n; i++)
    {
        processes[i].id = i + 1;
        cout << "Enter the Arrival Time and Burst Time of the process -> ";
        cin >> processes[i].arrivalTime >> processes[i].burstTime;
    }

    // Sort by arrival time initially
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
                if (index == -1 || processes[j].burstTime < processes[index].burstTime)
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

    cout << "\nProcessID\tArrival Time\tBurst Time\tCompletion Time\tTurnAround Time\tWaiting Time\n";
    for (auto &p : processes)
    {
        cout << p.id << "\t\t"
             << p.arrivalTime << "\t\t"
             << p.burstTime << "\t\t"
             << p.completionTime << "\t\t"
             << p.turnAroundTime << "\t\t"
             << p.waitTime << endl;
    }

    // Gantt Chart
    cout << "\nGantt Chart\n";
    cout << "0 |";
    int time = 0;
    for (auto &p : processes)
    {
        if (time < p.arrivalTime)
        {
            cout << " idle | " << p.arrivalTime << " |";
            time = p.arrivalTime;
        }
        for (int i = 0; i < p.burstTime; i++)
        {
            cout << " p" << p.id << " |";
        }
        cout << " " << p.completionTime << " |";
        time = p.completionTime;
    }
    cout << endl;

    return 0;
}
