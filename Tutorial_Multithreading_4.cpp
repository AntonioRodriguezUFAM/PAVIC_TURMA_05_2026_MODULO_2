

// Tutorial 4: Thread-safe Data Structures
#include <iostream>
#include <mutex>
#include <queue>
#include <thread>

std::mutex mtx;
std::queue<int> my_queue;

void push_value(int value) {
   std::unique_lock<std::mutex> lock(mtx);
   my_queue.push(value);
   lock.unlock();
}

int main() {
   std::thread t1(push_value, 1);
   std::thread t2(push_value, 2);
   t1.join();
   t2.join();
   return 0;
}
