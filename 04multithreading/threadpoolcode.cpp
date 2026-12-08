#include <iostream>
#include <thread>
#include <vector>
#include <queue>
#include <functional>
#include <mutex>
#include <condition_variable>
#include <chrono>

using namespace std;

class ThreadPool {

public:

    // Constructor
    ThreadPool(int numThreads) : stop(false) {

        // Create the required number of worker threads
        for (int i = 0; i < numThreads; i++) {

            // Add a new thread to the workers vector
            workers.emplace_back([this]() {

                // Worker thread continuously looks for tasks
                while (true) {

                    // Variable to store the task
                    function<void()> task;

                    {
                        // Lock the task queue
                        unique_lock<mutex> lock(queueMutex);

                        // Wait until a task is available or pool is stopping
                        condition.wait(lock, [this]() {
                            return stop || !tasks.empty();
                        });

                        // If stopping and no tasks remain, exit
                        if (stop && tasks.empty()) {
                            return;
                        }

                        // Get the first task from the queue
                        task = move(tasks.front());

                        // Remove that task from the queue
                        tasks.pop();
                    }

                    // Execute the task outside the locked section
                    task();
                }
            });
        }
    }

    // Function to submit tasks
    void submit(function<void()> task) {

        {
            // Lock the queue before modifying it
            unique_lock<mutex> lock(queueMutex);

            // Insert the task into the queue
            tasks.push(move(task));
        }

        // Wake up one waiting worker thread
        condition.notify_one();
    }

    // Destructor
    ~ThreadPool() {

        {
            // Lock the queue
            unique_lock<mutex> lock(queueMutex);

            // Tell worker threads to stop
            stop = true;
        }

        // Wake up all waiting worker threads
        condition.notify_all();

        // Wait for all worker threads to finish
        for (int i = 0; i < workers.size(); i++) {
            workers[i].join();
        }
    }

private:

    // Stores all worker threads
    vector<thread> workers;

    // Stores pending tasks
    queue<function<void()>> tasks;

    // Protects the shared task queue
    mutex queueMutex;

    // Wakes up worker threads when tasks arrive
    condition_variable condition;

    // Indicates whether the pool should stop
    bool stop;
};


// Function that simulates sending an email
void sendEmail(const string& recipient) {

    cout << "Sending email to " << recipient
         << " on thread "
         << this_thread::get_id() << endl;

    // Simulate email processing time
    this_thread::sleep_for(chrono::seconds(1));

    cout << "Email sent to " << recipient << endl;
}


int main() {

    // Create a thread pool with 10 worker threads
    ThreadPool pool(10);

    // Submit 25 email tasks
    for (int i = 1; i <= 25; i++) {

        string recipient = "user" + to_string(i) + "@gmail.com";

        // Submit email task to the thread pool
        pool.submit([recipient]() {

            sendEmail(recipient);

        });
    }

    // Destructor runs automatically when pool goes out of scope
    // It waits for all submitted tasks to finish

    return 0;
}