#ifndef __FIXED_LIFO
#define __FIXED_LIFO

#include <iostream>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>
#include <condition_variable>
#include <chrono>
#include <functional>


template <typename T> class fixed_lifo{
private :
    std::deque<T> memory;

    std::mutex deque_mutex_;
    std::condition_variable cv_;

    size_t memsize;

    size_t getsize(){
        std::lock_guard<std::mutex> lock(deque_mutex_);
        return memory.size();
    }

public :

    auto get(){
        std::unique_lock<std::mutex> lock(deque_mutex_);
        if(memory.size()==0){
            printf("Waiting new signal\n");
            cv_.wait(lock);
        }
        printf("Signal Loaded\n");
        auto v=std::move(memory.back());
        memory.pop_back();
        printf("Storage = %d of %d\n",memory.size(),memsize);
        return v;
    }

    bool get(uint32_t us_to,T* d){
        std::unique_lock<std::mutex> lock(deque_mutex_);
        if(memory.size()==0){
            printf("Waiting new signal\n");
            std::cv_status es=cv_.wait_for(lock,std::chrono::microseconds(us_to));
            if(es==std::cv_status::timeout) return false;
        }
        printf("Signal Loaded\n");
        *d=std::move(memory.back());
        memory.pop_back();
        printf("Storage = %d of %d\n",memory.size(),memsize);
        return true;
    }

    auto set(T value){
        {
            std::unique_lock<std::mutex> lock(deque_mutex_);
            memory.emplace_back(std::move(value));
            if(memory.size()>memsize) memory.pop_front();
            printf("Storage = %d of %d\n",memory.size(),memsize);
        }
        cv_.notify_one();
    }

    fixed_lifo(size_t dim){
        memsize=dim;
    }
};



template <typename T> class fixed_fifo{
private :
    std::deque<T> memory;

    std::mutex deque_mutex_;
    std::condition_variable cv_;

    size_t memsize;

    size_t getsize(){
        std::lock_guard<std::mutex> lock(deque_mutex_);
        return memory.size();
    }

public :

    auto get(){
        std::unique_lock<std::mutex> lock(deque_mutex_);
        if(memory.size()==0){
            printf("Waiting new signal\n");
            cv_.wait(lock);
        }
        printf("Signal Loaded\n");
        auto v=std::move(memory.front());
        memory.pop_front();
        printf("Storage = %d of %d\n",memory.size(),memsize);
        return v;
    }

    bool get(uint32_t us_to,T* d){
        std::unique_lock<std::mutex> lock(deque_mutex_);
        if(memory.size()==0){
            printf("Waiting new signal\n");
            std::cv_status es=cv_.wait_for(lock,std::chrono::microseconds(us_to));
            if(es==std::cv_status::timeout) return false;
        }
        printf("Signal Loaded\n");
        *d=std::move(memory.front());
        memory.pop_front();
        printf("Storage = %d of %d\n",memory.size(),memsize);
        return true;
    }

    auto set(T value){
        {
            std::unique_lock<std::mutex> lock(deque_mutex_);
            memory.emplace_back(std::move(value));
            if(memory.size()>memsize) memory.pop_front();
            printf("Storage = %d of %d\n",memory.size(),memsize);
        }
        cv_.notify_one();
    }

    fixed_fifo(size_t dim){
        memsize=dim;
    }
};



#endif
