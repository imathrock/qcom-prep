#include<iostream>
#include<memory>
#include<thread>
#include<vector>
#include<mutex>
#include<atomic>

std::mutex gLock;

static std::atomic<int> shared = 0;

// void shared_increment(){
//     std::lock_guard<std::mutex> gLockguard(gLock);
//     try{
//         shared++; 
//         throw "Tyger Tyger\n";
//     }
//     catch(...){
//         std::cout<<"Burning Bright\n";
//         return;
//     }
// }
 

void shared_increment(){
    // std::lock_guard<std::mutex> gLockguard(gLock);
    shared++; 
}

void test(size_t x){
    for (size_t i = 0; i < x; i++){
        std::cout<<i<<" ";
    }
    std::cout<<"\nHello from " << std::this_thread::get_id() << " thread!\n";
}

int main(){
    
    std::vector<std::thread> threads; 
    for (size_t i = 0; i < 1000; i++){
        threads.push_back(std::thread(&shared_increment));
    }
    for (size_t i = 0; i < 1000; i++){
        threads[i].join();
    }
    std::cout<<shared << "\n";
    
    std::cout<<"Hello main thread!\n";
    return 0;
}