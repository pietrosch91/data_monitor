#ifndef __MONITOR_FIFO
#define __MONITOR_FIFO

#include <iostream>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>
#include <condition_variable>
#include <chrono>
#include <functional>

template <typename T> class monitor_fifo{
private :
    std::deque<T> memory;

    std::mutex deque_mutex_;
    std::condition_variable cv_;

    size_t getsize(){
        std::lock_guard<std::mutex> lock(deque_mutex_);
        return memory.size();
    }

    void add_value(T value){
        {
            std::unique_lock<std::mutex> lock(deque_mutex_);
            memory.emplace_back(std::move(value));
        }
        cv_.notify_one();
    }

public :

//     auto get(){
//         std::unique_lock<std::mutex> lock(deque_mutex_);
//         while(memory.size()==0){
// //             printf("Waiting new signal\n");
//             cv_.wait(lock);
//         }
// //         printf("Signal Loaded %d\n",memory.size());
//         auto v=std::move(memory.front());
//         memory.pop_front();
// //         printf("Storage = %d \n",memory.size());
//         return v;
//     }

    bool get(double timeout_seconds,T* d){
        std::unique_lock<std::mutex> lock(deque_mutex_);
        if(memory.size()==0){
//             printf("Waiting new signal\n");
            std::cv_status es=cv_.wait_for(lock,std::chrono::duration<double>(timeout_seconds));
            if(es==std::cv_status::timeout) return false;
//             if(memory.size()==0) return false;
        }
//         printf("Signal Loaded\n");
        *d=std::move(memory.front());
        memory.pop_front();
//         printf("Storage = %d\n",memory.size());
        return true;
    }

    bool set(T *value,size_t Threshold=0){
        std::unique_lock<std::mutex> lock(deque_mutex_,std::defer_lock);
        if(Threshold==0){
            lock.lock();
            memory.emplace_back(std::move(*value));
            lock.unlock();
            cv_.notify_one();
            return true;
        }
        lock.lock();
        if(memory.size()<Threshold){
            memory.emplace_back(std::move(*value));
            lock.unlock();
            cv_.notify_one();
            return true;
        }
        lock.unlock();
        return false;
    }

    void clear(){
        std::unique_lock<std::mutex> lock(deque_mutex_);
        memory.clear();
    }
  /*
        {
            std::unique_lock<std::mutex> lock(deque_mutex_);
            memory.emplace_back(std::move(value));
//             if(memory.size()>memsize) memory.pop_front();
//             printf("Storage = %d\n",memory.size());
        }
        cv_.notify_one();
        return getsize();
    }*/

};



#endif
