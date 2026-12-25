#include<iostream>
#include<memory>
#include<thread>
#include<vector>
#include <condition_variable>
#include<mutex>
#include<atomic>
#include<queue>
#include<optional>
#include<functional>
#include<type_traits>
#include<future>

#define NUM_THREADS 128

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


class threadpool
{
private:
    int numthreads;
    BlockingQueue<std::function<void()>> BQ;
    std::vector<std::thread> threads;

    void worker(){
        auto func = BQ.pop();
        while (func!=std::nullopt){
            func.value()();
            func = BQ.pop();
        }
    };
public:
    threadpool(int N) : numthreads(N) {
        for (size_t i = 0; i < numthreads; i++){
            threads.push_back(std::thread([this] {worker();}));
        }
    };

    template <typename F>
    std::future<int> submit(F f){
        auto task = std::make_shared<std::packaged_task<int()>>(f);
        std::future<int> res = task->get_future();
        BQ.push([task]{(*task)();});
        return res;
    };

    ~threadpool(){        
        BQ.close();
        for (size_t i = 0; i < numthreads; i++){ threads[i].join(); }
    };
};

int test(){
    int x = rand();
    std::this_thread::sleep_for(std::chrono::nanoseconds(x));
    std::cout<<std::this_thread::get_id()<<"\n";
    return 0;
}


int main(){

    threadpool threads(NUM_THREADS);

    for (size_t i = 0; i < 128; i++){
        threads.submit(&test);
    }


    return 0;
}