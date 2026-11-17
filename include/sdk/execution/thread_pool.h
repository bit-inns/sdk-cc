#ifndef SDK_EXECUTION_THREAD_POOL_H
#define SDK_EXECUTION_THREAD_POOL_H

#include <atomic>
#include <condition_variable>
#include <functional>
#include <future>
#include <mutex>
#include <queue>
#include <thread>
#include <type_traits>


namespace sdk::execution
{


class thread_pool
{
private:

  std::atomic<bool> r_;

  std::vector<std::thread> workers_;

  std::mutex mtx_;
  std::condition_variable cv_;

  std::queue<std::function<void()>> tasks_;

public:

  thread_pool(int c) : r_(true) {
    workers_.reserve(c);
    while(c--) {
      workers_.emplace_back(&thread_pool::thread_run, this);
    }
  }
  thread_pool() : thread_pool(default_thread_size()) {}
  
  ~thread_pool() {
    {
      std::lock_guard lock(mtx_);
      r_ = false;
    }
    cv_.notify_all();
    for (auto& worker : workers_) {
      if (worker.joinable()) worker.join();
    }
  }
  
  thread_pool(thread_pool&&) = delete;
  
  thread_pool &operator=(const thread_pool &tp) = delete;

  /**
   * Execute a task asynchronously. 
   * Sample usage: 
   * 1. modify(int &x); int x; tp.exec(modify, std::ref(x));
   * 2. print(const int &x); int x; tp.exec(print, 10); tp.exec(print, x);
   * The main caveat is the reference conversion of std::apply, std::make_tuple.
   * @param f the callable
   * @param args the function params, use std::ref when pass lvalues
   * @return std::future containing the task's result
   * @throws std::runtime_error if the thread pool is stopped
   * @note !!Referenced objects must remain alive until task completion.
   */
  template<typename F, typename ...Args>
  auto exec(F &&f, Args &&...args) -> std::future<std::invoke_result_t<std::decay_t<F>, std::decay_t<Args>...>> 
  {
    using result_type = std::invoke_result_t<std::decay_t<F>, std::decay_t<Args>...>;
    auto task = std::make_shared<std::packaged_task<result_type()>>(
      [fn = std::forward<F>(f), values = std::make_tuple(std::forward<Args>(args)...)]() mutable -> result_type {
        return std::apply(std::move(fn), std::move(values));
      }
    );
    auto result = task->get_future();
    {
      std::lock_guard lock(mtx_);
      if (!r_) throw std::runtime_error("thread_pool terminated before task executed");
      tasks_.emplace([task]() -> void { (*task)(); });
    }
    cv_.notify_one();
    return result;
  }

private:

  void thread_run() {
    for (;;) {
      std::function<void()> task;
      {
        std::unique_lock lock(mtx_);
        cv_.wait(lock, [this]() { return !r_ || !tasks_.empty(); });
        if (tasks_.empty()) return;
        task = std::move(tasks_.front()); tasks_.pop();
      }
      task();
    }
  }

  static inline int default_thread_size()
  {
#if defined(_SC_NPROCESSORS_ONLN)
    long result = sysconf(_SC_NPROCESSORS_ONLN);
    if (result > 0)
      return result;
#endif // defined(_SC_NPROCESSORS_ONLN)
    return 4;
  }
};


} // namespace sdk::execution


#endif // #ifndef SDK_EXECUTION_THREAD_POOL_H