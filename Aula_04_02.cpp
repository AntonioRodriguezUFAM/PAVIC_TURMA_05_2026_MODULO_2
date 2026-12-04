#include<iostream>
#include<stdint.h>

#include <chrono> // Timer

#include <vector>
#include <thread>


#define STB_IMAGE_IMPLEMENTATION
#include "stb_image/stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image/stb_image_write.h"

// Number of Images channels

#define CHANNEL_NUM 4

using namespace std;

using namespace std::chrono; // Timer


// Function to process a portion of the image in a separate thread (for multithreading)
void process_image_chunk(unsigned char* img, int start, int end) {
	for (int i = start; i < end; i += 3) {
		img[i + 1] = 255; // Set the green channel to maximum
		img[i + 2] = 55;  // Modify the blue channel to 55
	}
}

// Function to process the image in a single-threaded way
void process_image_single_thread(unsigned char* img, int total_pixels) {
	for (int i = 0; i < total_pixels; i += 3) {
		img[i + 1] = 255; // Set the green channel to maximum
		img[i + 2] = 55;  // Modify the blue channel to 55
	}
}

// RGB --> Gray
// Y = 0.299 * R + 0.587 * G + 0.114 * B
// Function to process the image in a single-threaded way
void process_image_single_thread_Gray(unsigned char* img, int total_pixels) {
	for (int i = 0; i < total_pixels; i += 3) {
		img[i ] = 0.299 * img[i]; // Set the green channel to maximum
		img[i + 1] = 0.587 * img[i + 1]; // Set the green channel to maximum
		img[i + 2] = 0.114 * img[i + 2];  // Modify the blue channel to 55
	}
}




int main() {

	std::cout << std::endl;
	std::cout << "----------------------------------------------------------------------" << std::endl;
	std::cout << "-------------------------- IMPACT LAB 2026 ---------------------------" << std::endl;
	std::cout << "--------------------------  ICOMP - UFAM   ---------------------------" << std::endl;
	std::cout << "--------------------------   TURMA 2026    ---------------------------" << std::endl;
	std::cout << std::endl;
	std::cout << "--------------------------   Programação em Image Filter --------------------" << std::endl;


	std::cout << "                     Prog. Antonio Souto Rodriguez                    " << std::endl;
	std::cout << "----------------------------------------------------------------------" << std::endl;
	std::cout << std::endl;


	// images size and properties bpp = bit per pixel
	//int width, height, bpp;
	//int width, height, original_no_channels;
	//int desired_no_channels = 5;


	// Load the Images and save
	//unsigned char* rgb_image = stbi_load("Mountain.jpg", &width, &height, &original_no_channels, desired_no_channels);
	//unsigned char* rgb_image = stbi_load("image/Mountain.jpg", &width, &height, &bpp, CHANNEL_NUM);


	// images size and properties bpp = bit per pixel
	int width, height, bpp;

	// Load the Images and save

	auto start_1 = high_resolution_clock::now(); // Start Timer

	unsigned char* rgb_image = stbi_load("image/Mountain.jpg", &width, &height, &bpp, CHANNEL_NUM);

	 //unsigned char* rgb_image = stbi_load("image/ship_4k_rgba.png", &width, &height, &bpp, CHANNEL_NUM);



	auto end_1 = high_resolution_clock::now(); // End Timer


	std::cout << "--------------------------   Load Image STB !!     ---------------------" << std::endl;
	auto duration_1 = duration_cast<milliseconds>(end_1 - start_1);
	std::cout << "Load Time: " << duration_1.count() << " ms" << std::endl;

	std::cout << std::endl;

	if (rgb_image == NULL) {
		printf("Error in loading the image\n");
		exit(1);
	}

	cout << "Loaded image with a width of : " << width << " a height of: " << height << " Channel number : " << CHANNEL_NUM << endl;
	cout << "Image size: " << width * height * CHANNEL_NUM << endl;

	int Image_size = width * height * CHANNEL_NUM;

	// Process the image to make green!!

	////for (int i = 0;i < width * height * 3;i += 3) {
	auto start_4 = high_resolution_clock::now(); // Start Timer
	//for (int i = 0;i < Image_size;i += 3) {

	//	// RGB
	//	//rgb_image[i] = 255; // RED
	//	rgb_image[i + 1] =	255; // GREEN
	//	rgb_image[i + 2] =	55;  // BLUE
	//}


	auto end_4 = high_resolution_clock::now(); // End Timer


	//---------------------------------------------------------------------------------


	// Total number of pixels to process (for RGB channels)
	int total_pixels = width * height * 3;

	// ---------------- Single-Threaded Processing ----------------
	unsigned char* single_thread_img = (unsigned char*)malloc(width * height * CHANNEL_NUM);

	memcpy(single_thread_img, rgb_image, width * height * CHANNEL_NUM);

	auto start_single_thread = std::chrono::high_resolution_clock::now();

	//process_image_single_thread(single_thread_img, total_pixels);
	
	process_image_single_thread_Gray(single_thread_img, total_pixels);

	auto stop_single_thread = std::chrono::high_resolution_clock::now();
	auto duration_single_thread = std::chrono::duration_cast<std::chrono::milliseconds>(stop_single_thread - start_single_thread);

	// Write single-threaded result to PNG
	stbi_write_png("image/Outputs/SingleThreaded_GrayPNG.png", width, height, CHANNEL_NUM, single_thread_img, width * CHANNEL_NUM);
	free(single_thread_img);

	// ---------------- Multithreaded Processing ----------------
	unsigned char* multi_thread_img = (unsigned char*)malloc(width * height * CHANNEL_NUM);
	memcpy(multi_thread_img, rgb_image, width * height * CHANNEL_NUM);

	const int num_threads = 4;
	int chunk_size = total_pixels / num_threads;
	vector<thread> threads;

	auto start_multi_thread = std::chrono::high_resolution_clock::now();

	for (int i = 0; i < num_threads; ++i) {
		int start = i * chunk_size;
		int end = (i == num_threads - 1) ? total_pixels : (i + 1) * chunk_size;
		threads.push_back(thread(process_image_chunk, multi_thread_img, start, end));
	}

	for (auto& th : threads) {
		th.join();
	}

	auto stop_multi_thread = std::chrono::high_resolution_clock::now();
	auto duration_multi_thread = std::chrono::duration_cast<std::chrono::milliseconds>(stop_multi_thread - start_multi_thread);


	//------------------------------------------------------------------------------

	auto start_2 = high_resolution_clock::now(); // Start Timer

	// write images JPG ou PNG
	stbi_write_png("image/Outputs/ImagePNG_01_Red.png", width, height, CHANNEL_NUM, rgb_image, width * CHANNEL_NUM);
	auto end_2 = high_resolution_clock::now(); // End Timer

	auto start_3 = high_resolution_clock::now(); // Start Timer
	stbi_write_jpg("image/Outputs/imageJPG_01_Red.jpg", width, height, CHANNEL_NUM, rgb_image, 100);
	auto end_3 = high_resolution_clock::now(); // End Timer

	stbi_image_free(rgb_image);

	auto duration_4 = duration_cast<milliseconds>(end_4 - start_4);
	std::cout << "Green images Filter Time: " << duration_4.count() << " ms" << std::endl;


	// Display timing results
	cout << "Single-threaded image processing time: " << duration_single_thread.count() << " ms" << endl;
	cout << "Multithreaded image processing time: " << duration_multi_thread.count() << " ms" << endl;

	cout << "Image processing completed." << endl;


	auto duration_2 = duration_cast<milliseconds>(end_2 - start_2);
	std::cout << "Write images PNG Time: " << duration_2.count() << " ms" << std::endl;

	auto duration_3 = duration_cast<milliseconds>(end_3 - start_3);
	std::cout << "Write images JPG Time: " << duration_3.count() << " ms" << std::endl;

	std::cout << std::endl;


	std::cout << std::endl;


	return 0;


}