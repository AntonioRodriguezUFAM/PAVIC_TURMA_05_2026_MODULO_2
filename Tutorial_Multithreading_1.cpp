// Tutorial 1: Introduction to C++ Multithreading
#include <iostream>
#include <thread>


#include <chrono> // Timer

using namespace std;
using namespace std::chrono; // Timer

void print_hello() {
   std::cout << "Hello from thread!" << std::endl;
}

void print_hello_1() {
	std::cout << "Hello_1 from thread!" << std::endl;
}

int main() {
	auto start = high_resolution_clock::now(); // Start Timer
   std::thread t(print_hello); // Print thread

   std::thread t_1(print_hello_1); // Print thread

   std::cout << "Hello from Main!" << std::endl;


   std::cout << "Main Stopped!" << std::endl;
   auto end = high_resolution_clock::now(); // End Timer
   t.join();
   t_1.join();

   auto end_1 = high_resolution_clock::now(); // End Timer


   auto duration = duration_cast<milliseconds>(end - start);
   //auto duration = duration_cast<nanoseconds>(end - start);
   std::cout << "Time Main : " << duration.count() << " ms" << std::endl;

   auto duration_1 = duration_cast<milliseconds>(end_1 - start);
   //auto duration_1 = duration_cast<nanoseconds>(end_1 - start);
   std::cout << "Time Thread : " << duration_1.count() << " ms" << std::endl;

   return 0;
}
