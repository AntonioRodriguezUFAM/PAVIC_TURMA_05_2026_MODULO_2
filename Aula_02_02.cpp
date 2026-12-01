
#include <iostream>

#include <string>


#include <fstream>



#include <chrono> // Timer

using namespace std;
using namespace std::chrono; // Timer



int main() {
	ofstream image;
	ifstream image_1;

	image_1.open("image/Input.ppm");
	image.open("image/Outputs/Imput_copy.ppm");


	string type = "", width = "", height = "", RGB = "";

	/*int Width_int = stoi (width);
	int height_int = stoi(height);*/

	// Copy to Memory
	image_1 >> type;
	cout << type << endl;
	image_1 >> width;
	cout << width<<" ";
	image_1 >> height;
	cout << height << endl;
	image_1 >> RGB;
	cout << RGB << endl;
	
	// Copy Header to New Image
	image << type<<endl;
	image << width << " "<< height<<endl;
	image << RGB << endl;
	


	string Red = "", Green = "", Blue = "";
	//int Red_int = stoi (Red);


	// Timer Start!!
	auto start = high_resolution_clock::now(); // Start Timer

	while (!image_1.eof()) {
		

		image_1 >> Red;
		image_1 >> Green;
		image_1 >> Blue;

		//cout << Red << " " << Green << " " << Blue << endl;  
		// 
		//Filtro 
		/*Red_int = Red_int + 10;
		    
		image << Red_int << " ";*/

		image << Red << " ";
		image << Green<< " ";
		image << Blue << " ";  

		


	}

	// Timer Stop!!
	auto end = high_resolution_clock::now(); // End Timer

	auto duration = duration_cast<milliseconds>(end - start);

	//std::cout << " Image Size: " <<  << " ms" << std::endl;
	std::cout << "Sequential Invert Color Time: " << duration.count() << " ms" << std::endl;
	

	




	
	//if (image.is_open())
	//{
	//	// Header Images !!
	//	image << "P3" << endl;
	//	image << "100 50" << endl;
	//	image << "255" << endl;


	//	// Body Images !!
	//	//image << "255 0 0" << endl; // RGB= RED
	//	//image << "0 255 0" << endl; // RGB= GREEN 
	//	//image << "0 0 255" << endl; // RGB= BLUE 
	//	//image << "255 255 0" << endl; // RGB= YELLOW 
	//	//image << "255 255 255" << endl; // RGB= WHITE 
	//	//image << "0 0 0" << endl;	// RGB= BLACK 

	//	/*for (int y = 0; y < 100; y++) {
	//		for (int x = 0; x < 50; x++) {

	//			image << "255 0 0\n";

	//			if (x > 25) {

	//			}
	//		}
	//	}*/

	//	for (int y = 0; y < 100; y++) {
	//		for (int x = 0; x < 50; x++) {
	//			if (x < 25) {
	//				image << y << " " << "255 255\n";
	//			}
	//			else {
	//				image << x << " " << y << " " << "0\n";
	//			}
	//		}
	//	}


	//}


	image.close();
	image_1.close();




	return 0;
}