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
#include<string>
#include<stdexcept>

#define NUM_THREADS 32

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
        if(!closed){ queue_bq.push(t); }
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
    threadpool(int N) {
        for (size_t i = 0; i < N; i++){
            threads.push_back(std::thread([this] {worker();}));
        }
    };

    template <typename F>
    std::future<std::invoke_result_t<F>> submit(F f){
        using R = std::invoke_result_t<F>;
        auto task = std::make_shared<std::packaged_task<R()>>(f);
        std::future<R> res = task->get_future();
        BQ.push([task]{(*task)();});
        return res;
    };

    ~threadpool(){        
        BQ.close();
        for (size_t i = 0; i < threads.size(); i++){ threads[i].join(); }
    };
};

int test(){
    int x = rand();
    std::this_thread::sleep_for(std::chrono::nanoseconds(x));
    std::cout<<std::this_thread::get_id()<<"\n";
    return 0;
}


// int main(){

//     threadpool threads(NUM_THREADS);


//     std::cout << "Test phrase -=-=-=-=-=-=-=-=-=-\n";

//     return 0;
// }

// int main(){
//     threadpool pool(NUM_THREADS);
    
//         for (size_t i = 0; i < 128; i++){
//             pool.submit(&test);
//         }

//     auto a = pool.submit([]{ return 42; });
//     auto b = pool.submit([]{ return std::string("hello"); });
//     auto c = pool.submit([]{ std::cout << "void job\n"; });
//     auto d = pool.submit([]() -> int { throw std::runtime_error("oops"); });

//     std::cout << a.get() << "\n";
//     std::cout << b.get() << "\n";
//     c.get();
//     try { d.get(); }
//     catch (const std::exception& e) { std::cout << "caught: " << e.what() << "\n"; }
//     return 0;
// }