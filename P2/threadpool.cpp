#include<iostream>
#include<memory>
#include<thread>
#include<vector>
#include <condition_variable>
#include<mutex>
#include<atomic>
#include<queue>
#include<optional>

template <typename T>
class BlockingQueue{
private:
    bool closed = false;
    std::mutex mutex_bq;
    std::condition_variable cv_bq;
    std::queue<T> queue_bq;
public:

    BlockingQueue(){};

    void push(T t){
        std::unique_lock<std::mutex> lock(mutex_bq);
        if(!closed){
                queue_bq.push(t);
            }
        lock.unlock();
        cv_bq.notify_one();
    };

    std::optional<T> pop(){
        std::unique_lock<std::mutex> lock(mutex_bq);
        if(!queue_bq.empty()){
            T res = queue_bq.front();
            queue_bq.pop();
            return res;
        }else{
            if(closed){
                return std::nullopt;
            }else{
                cv_bq.wait(lock,[this] { return !queue_bq.empty() || closed; } );
                if (!queue_bq.empty()){
                    T res = queue_bq.front();
                    queue_bq.pop();
                    return res;
                }else{
                    return std::nullopt;
                }
            }
        }
    };

    void close(){ 
        std::unique_lock<std::mutex> lock(mutex_bq);
            closed = true; 
        lock.unlock();
        cv_bq.notify_all();
    };

};

void producer(BlockingQueue<int>* bq){
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    int num = rand()%100;
    bq->push(num);
    std::cout<< "pushed\n"; //<< num << "\n";
}

void consumer(BlockingQueue<int>* bq){
    std::optional<int> num = bq->pop();
    std::cout<< "pop";// << (num.has_value() ? num.value() : -1) << "\n";
}

int main(){

    BlockingQueue<int> bq;

    std::vector<std::thread> prod;
    std::vector<std::thread> cons;

    // Producer threads
    for (int i = 0; i < 100; i++){
        prod.push_back(std::thread(&producer, &bq));
    }
    // consumer threads
    for (int i = 0; i < 100; i++){
        cons.push_back(std::thread(&consumer, &bq));
    }
    
    // bq.close();
    // std::cout<<bq.pop().value();

    for (size_t i = 0; i < 100; i++){
        prod[i].join();
        cons[i].join();
    }
    
    return 0;
}