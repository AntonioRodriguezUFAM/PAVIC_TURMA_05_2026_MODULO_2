
#pragma once

// PPM Image processing - MultiThreads - Impact Lab 2026

#include <iostream>
#include <fstream>
#include <vector>
#include <thread>

#include <chrono> // Timer

using namespace std;
using namespace std::chrono; // Timer




// Pixel structure to hold RGB values
struct Pixel {
    int r, g, b;
};

// Class Image handles PPM image loading, saving, and processing
class Image {
public:
    int width = 0, height = 0, max_color = 0;
    vector<Pixel> pixels;

    Image() = default;

    Image(int w, int h, int m) {
        width = w;
        height = h;
        max_color = m;
        pixels.resize(width * height);
    }

    //~Image() = default;

    ~Image() {
        pixels.clear();

    }


    // Load PPM Images FILE >> MEMORY
    void loadPPM(const string& filename) {
        ifstream infile(filename, ios::binary);
        if (!infile.is_open()) {
            cerr << "Error: Could not open file " << filename << endl;
            return;
        }
        string magic_number;
        infile >> magic_number >> width >> height >> max_color;
        pixels.resize(width * height);

        for (int i = 0; i < width * height; ++i) {
            Pixel pixel;
            infile >> pixel.r >> pixel.g >> pixel.b;
            pixels[i] = pixel;
        }

        infile.close();
    }

    // Save PPM Image MEMORY >>> FILE
    void savePPM(const string& filename) const {
        ofstream outfile(filename, ios::binary);
        if (!outfile.is_open()) {
            cerr << "Error: Could not save file " << filename << endl;
            return;
        }
        outfile << "P6" << endl << width << " " << height << endl << max_color << endl;

        for (const auto& pixel : pixels) {
            outfile << static_cast<unsigned char>(pixel.r)
                << static_cast<unsigned char>(pixel.g)
                << static_cast<unsigned char>(pixel.b);
        }

        outfile.close();
    }

    // Invert colors (sequential processing)
    void invertColors() {
        //auto start = high_resolution_clock::now(); // Start Timer
        for (auto& pixel : pixels) {
            pixel.r = max_color - pixel.r;
            pixel.g = max_color - pixel.g;
            pixel.b = max_color - pixel.b;
        }
        //auto end = high_resolution_clock::now(); // End Timer
        //auto duration = duration_cast<milliseconds>(end - start);
        //std::cout << "Sequential Invert Color Time: " << duration.count() << " ms" << std::endl;
    }

    // Compute RGB Histogram (sequential processing)
    // Layout: [0..max_color] = Red, [max_color+1..2*max_color+1] = Green, [2*max_color+2..3*max_color+2] = Blue
    vector<int> Histogram() const {
        if (pixels.empty() || max_color <= 0) {
            return {};
        }

        const int bins = max_color + 1;
        vector<int> hist(bins * 3, 0);

        for (const auto& pixel : pixels) {
            if (pixel.r >= 0 && pixel.r <= max_color) hist[pixel.r]++;
            if (pixel.g >= 0 && pixel.g <= max_color) hist[bins + pixel.g]++;
            if (pixel.b >= 0 && pixel.b <= max_color) hist[2 * bins + pixel.b]++;
        }

        return hist;
    }

    // Compute RGB Histogram (multithreaded processing)
    vector<int> threadsHistogram() const {
        if (pixels.empty() || max_color <= 0) {
            return {};
        }

        const int bins = max_color + 1;
        const int total_bins = bins * 3;
        const int num_threads = thread::hardware_concurrency();

        vector<thread> threads(num_threads);
        vector<vector<int>> local_hists(num_threads, vector<int>(total_bins, 0));
        int chunk_size = (static_cast<int>(pixels.size()) + num_threads - 1) / num_threads;

        for (int i = 0; i < num_threads; ++i) {
            threads[i] = thread([this, i, chunk_size, bins, &local_hists]() {
                int start_idx = i * chunk_size;
                int end_idx = min(start_idx + chunk_size, static_cast<int>(pixels.size()));
                auto& local = local_hists[i];

                for (int j = start_idx; j < end_idx; ++j) {
                    const auto& p = pixels[j];
                    if (p.r >= 0 && p.r <= max_color) local[p.r]++;
                    if (p.g >= 0 && p.g <= max_color) local[bins + p.g]++;
                    if (p.b >= 0 && p.b <= max_color) local[2 * bins + p.b]++;
                }
                });
        }

        for (auto& t : threads) {
            if (t.joinable()) t.join();
        }

        // Merge thread-local histograms into final result
        vector<int> hist(total_bins, 0);
        for (int i = 0; i < num_threads; ++i) {
            for (int b = 0; b < total_bins; ++b) {
                hist[b] += local_hists[i][b];
            }
        }

        return hist;
    }

    // Invert colors (multithreaded processing)
    void threadsInvertColors() {
        const int num_threads = thread::hardware_concurrency();


        vector<thread> threads(num_threads);


        int chunk_size = (width * height + num_threads - 1) / num_threads; // Calculate chunk size


        auto start = high_resolution_clock::now(); // Start Timer

        // Process each chunk in a separate thread
        for (int i = 0; i < num_threads; ++i) {
            threads[i] = thread([this, i, chunk_size]() {
                int start_idx = i * chunk_size;
                int end_idx = min(start_idx + chunk_size, static_cast<int>(pixels.size()));
                for (int j = start_idx; j < end_idx; ++j) {
                    pixels[j].r = max_color - pixels[j].r;
                    pixels[j].g = max_color - pixels[j].g;
                    pixels[j].b = max_color - pixels[j].b;
                }
                });
        }

        // Wait for all threads to complete
        for (auto& t : threads) {
            if (t.joinable()) t.join();
        }

        auto end = high_resolution_clock::now(); // End Timer
        auto duration = duration_cast<milliseconds>(end - start);
        std::cout << "Parallel Invert Color Time: " << duration.count() << " ms" << std::endl;
    }
};
