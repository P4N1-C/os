#include <iostream>
#include <mutex>
#include <condition_variable>
#include <thread>

using namespace std;

class BinarySemaphore
{
private:
    mutex mtx;
    condition_variable cv;
    bool signal_flag;

public:
    BinarySemaphore() : signal_flag(false) {}

    void wait()
    {
        unique_lock<mutex> lock(mtx);
        cv.wait(lock, [this]
                { return signal_flag; });
        signal_flag = false;
    }

    void signal()
    {
        {
            lock_guard<mutex> lock(mtx);
            signal_flag = true;
        }
        cv.notify_one();
    }
};

void critical_section(int id, BinarySemaphore &sem)
{
    sem.wait();
    cout << "Thread " << id << " is in the critical section." << endl;
    this_thread::sleep_for(chrono::milliseconds(100));
    cout << "Thread " << id << " is exiting the critical section." << endl;
    sem.signal();
}

int main()
{
    BinarySemaphore sem;
    sem.signal();

    thread t1(critical_section, 1, ref(sem));
    thread t2(critical_section, 2, ref(sem));
    thread t3(critical_section, 3, ref(sem));

    t1.join();
    t2.join();
    t3.join();

    return 0;
}