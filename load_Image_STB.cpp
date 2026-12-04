#include<iostream>
#include<stdint.h>

#include <chrono> // Timer


#define STB_IMAGE_IMPLEMENTATION
#include "stb_image/stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image/stb_image_write.h"

// Number of Images channels

#define CHANNEL_NUM 3

using namespace std;

using namespace std::chrono; // Timer


#include<iostream>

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

	//unsigned char* rgb_image = stbi_load("image/Mountain.jpg", &width, &height, &bpp, CHANNEL_NUM);

	unsigned char* rgb_image = stbi_load("image/ship_4k_rgba.png", &width, &height, &bpp, CHANNEL_NUM);

	

	auto end_1 = high_resolution_clock::now(); // End Timer


	std::cout << "--------------------------   Load Image STB !!     ---------------------" << std::endl;
	auto duration_1 = duration_cast<milliseconds>(end_1 - start_1);
	std::cout << "Load Time: " << duration_1.count() << " ms" << std::endl;

	std::cout << std::endl;

	if (rgb_image == NULL) {
		printf("Error in loading the image\n");
		exit(1);
	}

	cout << "Loaded image with a width of : "<<width<<" a height of: "<<height<< " Channel number : "<< CHANNEL_NUM<<endl;
	cout << "Image size: " << width * height * CHANNEL_NUM << endl;
	
	auto start_2 = high_resolution_clock::now(); // Start Timer

	// write images JPG ou PNG
	stbi_write_png("image/Outputs/ImagePNG_01.png", width, height, CHANNEL_NUM, rgb_image, width * CHANNEL_NUM);
	auto end_2 = high_resolution_clock::now(); // End Timer

	auto start_3 = high_resolution_clock::now(); // Start Timer
	stbi_write_jpg("image/Outputs/imageJPG_01.jpg", width, height, CHANNEL_NUM, rgb_image, 100);
	auto end_3 = high_resolution_clock::now(); // End Timer

	stbi_image_free(rgb_image);


	auto duration_2 = duration_cast<milliseconds>(end_2 - start_2);
	std::cout << "Write images PNG Time: " << duration_2.count() << " ms" << std::endl;

	auto duration_3 = duration_cast<milliseconds>(end_3 - start_3);
	std::cout << "Write images JPG Time: " << duration_3.count() << " ms" << std::endl;

	std::cout << std::endl;


	std::cout << std::endl;


	return 0;


}