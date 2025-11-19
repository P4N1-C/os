#include <iostream>
#include <mutex>
#include <condition_variable>
#include <thread>

using namespace std;

class CountingSemaphore
{
private:
    mutex mtx;
    condition_variable cv;
    int count;

public:
    CountingSemaphore(int initial_count) : count(initial_count) {}

    void wait()
    {
        unique_lock<mutex> lock(mtx);
        cv.wait(lock, [this]
                { return count > 0; });
        count--;
    }

    void signal()
    {
        {
            lock_guard<mutex> lock(mtx);
            count++;
        }
        cv.notify_one();
    }

    int get_count() const
    {
        return count;
    }
};

void resource_access(int id, CountingSemaphore &sem)
{
    cout << "Thread " << id << " trying to acquire resource..." << endl;
    sem.wait();

    cout << "Thread " << id << " acquired resource. Resources left: " << sem.get_count() << endl;
    this_thread::sleep_for(chrono::milliseconds(500));

    cout << "Thread " << id << " releasing resource." << endl;
    sem.signal();
}

int main()
{
    CountingSemaphore sem(2);

    thread t1(resource_access, 1, ref(sem));
    thread t2(resource_access, 2, ref(sem));
    thread t3(resource_access, 3, ref(sem));
    thread t4(resource_access, 4, ref(sem));

    t1.join();
    t2.join();
    t3.join();
    t4.join();

    return 0;
}