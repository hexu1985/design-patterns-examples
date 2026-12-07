#pragma once

#include <string>
#include <thread>
#include <memory>
#include <atomic>
#include <functional>

#include "InterruptedException.hpp"

class Thread {
private:
    struct TaskBase {
        virtual ~TaskBase() {}

        virtual void run() = 0;
    };

    template <typename Fn>
    struct Task: public TaskBase {
        Task(Fn&& fn): f_(std::forward<Fn>(fn)) {}

        virtual void run() { 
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
    explicit Thread(Fn&& fn, Args&&... args)
    {
        task_ = create_task(std::forward<Fn>(fn), std::forward<Args>(args)...);
    }

    virtual ~Thread() {
        interrupt();
        if (thread_.joinable()) {
            join();
        }
    }
    
    void interrupt() {
#if 0
        stop_requested_ = true;
        table_.interrupt();
#endif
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
};

