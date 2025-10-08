#include <bits/stdc++.h>
using namespace std;

struct process
{
    int id;
    int arrivalTime;
    int burstTime;
    int remainingTime;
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
        processes[i].remainingTime = processes[i].burstTime;
    }

    // Sort initially by arrival time
    sort(processes.begin(), processes.end(), [](process &a, process &b)
         { return a.arrivalTime < b.arrivalTime; });

    int completed = 0;
    int currTime = 0;
    int prevTime = 0;

    vector<int> gantt; // to record process id at each time unit

    while (completed != n)
    {
        int index = -1;
        for (int i = 0; i < n; i++)
        {
            if (processes[i].arrivalTime <= currTime && processes[i].remainingTime > 0)
            {
                if (index == -1 || processes[i].remainingTime < processes[index].remainingTime)
                {
                    index = i;
                }
            }
        }

        if (index != -1)
        {
            // Run this process for 1 unit
            processes[index].remainingTime--;
            gantt.push_back(processes[index].id);
            currTime++;

            if (processes[index].remainingTime == 0)
            {
                processes[index].completionTime = currTime;
                processes[index].turnAroundTime = processes[index].completionTime - processes[index].arrivalTime;
                processes[index].waitTime = processes[index].turnAroundTime - processes[index].burstTime;
                completed++;
            }
        }
        else
        {
            // CPU idle
            gantt.push_back(-1);
            currTime++;
        }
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
    int t = 0;
    for (size_t i = 0; i < gantt.size();)
    {
        int pid = gantt[i];
        int start = i;
        while (i < gantt.size() && gantt[i] == pid)
        {
            i++;
        }
        int end = i;

        if (pid == -1)
            cout << " idle | " << end << " |";
        else
            cout << " p" << pid << " | " << end << " |";

        t = end;
    }
    cout << endl;

    return 0;
}
