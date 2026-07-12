#include <condition_variable>
#include <functional>
#include <future>
#include <iostream>
#include <mutex>
#include <queue>
#include <stdexcept>
#include <thread>
#include <type_traits>
#include <utility>
#include <vector>

class ThreadPool {
public:
    explicit ThreadPool(std::size_t workerCount) {
        if (workerCount == 0) throw std::invalid_argument{"Worker sayısı sıfır olamaz"};
        workers_.reserve(workerCount);
        for (std::size_t i = 0; i < workerCount; ++i) {
            workers_.emplace_back([this](std::stop_token stopToken) { worker(stopToken); });
        }
    }

    ~ThreadPool() {
        for (auto& workerThread : workers_) workerThread.request_stop();
        condition_.notify_all();
    }

    ThreadPool(const ThreadPool&) = delete;
    ThreadPool& operator=(const ThreadPool&) = delete;

    template <typename Function, typename... Args>
    auto submit(Function&& function, Args&&... args)
        -> std::future<std::invoke_result_t<Function, Args...>> {
        using Result = std::invoke_result_t<Function, Args...>;
        auto task = std::make_shared<std::packaged_task<Result()>>(
            [fn = std::forward<Function>(function),
             ... captured = std::forward<Args>(args)]() mutable {
                return std::invoke(std::move(fn), std::move(captured)...);
            });

        auto future = task->get_future();
        {
            std::lock_guard lock{mutex_};
            tasks_.push([task] { (*task)(); });
        }
        condition_.notify_one();
        return future;
    }

private:
    void worker(std::stop_token stopToken) {
        for (;;) {
            std::function<void()> task;
            {
                std::unique_lock lock{mutex_};
                condition_.wait(lock, stopToken,
                    [this] { return !tasks_.empty(); });
                if (tasks_.empty()) {
                    if (stopToken.stop_requested()) return;
                    continue;
                }
                task = std::move(tasks_.front());
                tasks_.pop();
            }
            task();
        }
    }

    std::mutex mutex_;
    std::condition_variable_any condition_;
    std::queue<std::function<void()>> tasks_;
    std::vector<std::jthread> workers_;
};

int main() {
    ThreadPool pool{4};
    std::vector<std::future<int>> results;
    for (int i = 1; i <= 12; ++i) {
        results.push_back(pool.submit([i] { return i * i; }));
    }

    for (auto& result : results) std::cout << result.get() << ' ';
    std::cout << '\n';
}

