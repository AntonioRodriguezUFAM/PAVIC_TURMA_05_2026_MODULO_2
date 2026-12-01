

// PPM Image processing - MultiThreads - Impact Lab 2026

#include <iostream>
#include <fstream>
#include <vector>
#include <thread>
#include <chrono> // Timer

using namespace std;
using namespace std::chrono; // Timer

#include "ppm_Images.h"


int main() {

    std::cout << std::endl;
    std::cout << "----------------------------------------------------------------------" << std::endl;
    std::cout << "-------------------------- PAVIC LAB 2026:  - UFAC   -----------" << std::endl;
    std::cout << "--------------------------        TURMA 2026    ----------------------" << std::endl;
    std::cout << std::endl;
    std::cout << "--------------------------   Parallel Programming --------------------" << std::endl;
    std::cout << "                       CODE: PPM Image Processing in C++              " << std::endl;
    std::cout << "                         - Sequential VS Parallel -                   " << std::endl;
    std::cout << "                         Prof. Antonio Souto Rodriguez                " << std::endl;
    std::cout << "----------------------------------------------------------------------" << std::endl;
    std::cout << std::endl;

    //int number;
    Image image;
    //image.loadPPM("image/Input.ppm");

    auto start_1 = high_resolution_clock::now(); // Start Timer
    image.loadPPM("image/sample_5184×3456.ppm");
    auto end_1 = high_resolution_clock::now(); // End Timer


    std::cout << "--------------------------   Load Image PPM     ---------------------" << std::endl;
    auto duration_1 = duration_cast<milliseconds>(end_1 - start_1);

    std::cout << "Load Time: " << duration_1.count() << " ms" << std::endl;

    std::cout << std::endl;

    std::cout << "----------------------  Run Sequential: Invert Color   ----------------" << std::endl;
    std::cout << std::endl;
    auto start = high_resolution_clock::now(); // Start Timer


    image.invertColors();       // Sequential Code

    auto end = high_resolution_clock::now(); // End Timer
    auto duration = duration_cast<milliseconds>(end - start);
    // auto duration = duration_cast<nanoseconds>(end - start);
    std::cout << "Sequential Invert Color Time: " << duration.count() << " ms" << std::endl;


    std::cout << std::endl;

    //std::cout << "----------------------  Run Parallel: Invert Color   ------------------" << std::endl;
    //std::cout << std::endl;
    //image.threadsInvertColors(); // Parallel Code
    //std::cout << std::endl;

    auto start_2 = high_resolution_clock::now(); // Start Timer
    image.savePPM("image/Outputs/Invert_output01.ppm");
    auto end_2 = high_resolution_clock::now(); // End Timer

    std::cout << "--------------------------   Save Image PPM     ----------------------" << std::endl;
    auto duration_2 = duration_cast<milliseconds>(end_2 - start_2);

    std::cout << "Save Time: " << duration_2.count() << " ms" << std::endl;



    std::cout << std::endl;
    std::cout << "                               Code: END                  " << std::endl;

    return 0;
}
