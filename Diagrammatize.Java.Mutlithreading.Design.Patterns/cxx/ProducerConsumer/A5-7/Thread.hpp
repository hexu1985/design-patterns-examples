#pragma once

#include <string>
#include <thread>
#include <memory>
#include <atomic>
#include <functional>

#include "ThreadInfo.hpp"
#include "InterruptedException.hpp"
#include "current_thread.hpp"

class Thread {
private:
    class TaskBase {
    public:
        virtual ~TaskBase() {}

        virtual void run() = 0;

        void set_thread_info(std::shared_ptr<ThreadInfo> thread_info) {
            thread_info_ = thread_info;
        }

        std::shared_ptr<ThreadInfo> get_thread_info() {
            return thread_info_;
        }

    private:
        std::shared_ptr<ThreadInfo> thread_info_;
    };

    template <typename Fn>
    struct Task: public TaskBase {
        Task(Fn&& fn): f_(std::forward<Fn>(fn)) {}

        virtual void run() { 
            current_thread::set_thread_info(this->get_thread_info());
            f_();
        }

        Fn f_;
    };

    template <typename Fn>
    static std::shared_ptr<Task<Fn>> create_task_aux(Fn&& fn)
    {
        return std::make_shared<Task<Fn>>(std::forward<Fn>(fn));
    }

    template <typename Fn, typename... Args>
    static std::shared_ptr<TaskBase> create_task(Fn&& fn, Args&&... args)
    {
        return create_task_aux(std::bind(std::forward<Fn>(fn), std::forward<Args>(args)...));
    }

public:
    template <typename Fn, typename... Args>
    explicit Thread(Fn&& fn, Args&&... args): thread_info_(std::make_shared<ThreadInfo>())
    {
        task_ = create_task(std::forward<Fn>(fn), std::forward<Args>(args)...);
        task_->set_thread_info(thread_info_);
    }

    virtual ~Thread() {
        interrupt();
        if (thread_.joinable()) {
            join();
        }
    }
    
    void interrupt() {
        thread_info_->stop_requested.store(true);
    } 
    
    void start() {
        thread_ = std::thread([task=task_]() { task->run(); });
    }

    void join() {
        if (thread_.joinable()) {
            thread_.join();
        }
    }

private:
    std::thread thread_;
    std::shared_ptr<TaskBase> task_;
    std::shared_ptr<ThreadInfo> thread_info_;
};

