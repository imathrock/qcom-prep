#include<iostream>
#include<thread>
#include<mutex>
#include<condition_variable>
// #include<chrono>

std::mutex gLock;
std::condition_variable gCV;

int main(){

    int result = 0;
    bool notified = false;

    // reporting thread, waits on work done by working thread. 
    std::thread waiting([&]{
        std::unique_lock<std::mutex> lock(gLock);
        // It's possible that threads can 
        if(!notified){
            gCV.wait(lock);
        }
        std::cout<<result<< "is the result\n";

    });

    // working thread
    std::thread worker([&]{
        std::unique_lock<std::mutex> lock(gLock);

        result = 44+44;
        notified = true;
        std::this_thread::sleep_for(std::chrono::seconds(3));
        std::cout<<"work done\n";

        gCV.notify_one();// Notifies just one thread that it can start. 
        // Likely gives an interrupt to the core. 
    });

    waiting.join();
    worker.join();

    return 0;
}