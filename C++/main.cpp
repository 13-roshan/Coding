#include <iostream>
#include <fstream>
#include <cmath>
#include <algorithm>

int main() {
    const int width = 600;
    const int height = 600;

    std::ofstream imageFile("generated_face_by_math.ppm");
    if (!imageFile.is_open()) {
        std::cerr << "Error creating file!" << std::endl;
        return 1;
    }

    // Write PPM Image Header
    imageFile << "P3\n" << width << " " << height << "\n255\n";

    // Loop through every single coordinate grid point
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            
            // Default background color matrix: The Tan Wall
            double r = 0.830; double g = 0.727; double b = 0.602;

            // 1. MATHEMATICAL EQUATION FOR THE HAIR (An asymmetrical parabolic curve)
            // Equation: (x - h)^2 / a^2 + (y - k)^2 / b^2 <= 1 (With sine wave distortion for hair texture)
            double hair_wave = 15.0 * sin(x / 10.0);
            if (y > 180 + hair_wave && y < 350 && std::pow(x - 300, 2) / 40000.0 + std::pow(y - 250, 2) / 25000.0 <= 1.0) {
                // The math assigns your exact charcoal hair color
                r = 0.150; g = 0.150; b = 0.150;
            }

            // 2. MATHEMATICAL EQUATION FOR THE FACE (An elongated vertical ellipse)
            // Center at (300, 380), semi-major axis = 160, semi-minor axis = 110
            if (std::pow(x - 300, 2) / 12100.0 + std::pow(y - 380, 2) / 25600.0 <= 1.0) {
                // If it is inside the face shape, override hair unless it's the top hair area
                if (y > 280) {
                    // Your exact warm skin tone matrix
                    r = 0.800; g = 0.620; b = 0.490;
                }
            }

            // 3. MATHEMATICAL EQUATION FOR THE EYES (Two small horizontal ellipses)
            // Left Eye center (255, 360), Right Eye center (345, 360)
            if ((std::pow(x - 255, 2) / 200.0 + std::pow(y - 360, 2) / 80.0 <= 1.0) ||
                (std::pow(x - 345, 2) / 200.0 + std::pow(y - 360, 2) / 80.0 <= 1.0)) {
                // Dark pupil/iris color matrix
                r = 0.180; g = 0.120; b = 0.100;
            }

            // 4. MATHEMATICAL EQUATION FOR THE LIPS (A trigonometric sine curve boundary)
            // Center around (300, 450)
            if (x >= 260 && x <= 340 && y >= 445 + 3.0 * sin((x - 300) / 10.0) && y <= 455 - 2.0 * cos((x - 300) / 10.0)) {
                // Your exact lip color intensity
                r = 0.680; g = 0.430; b = 0.380;
            }

            // 5. MATHEMATICAL EQUATION FOR THE SHIRT COLLAR (A V-shaped linear inequality)
            // Equation: y > absolute_value(x) + offset
            if (y > 500 + std::abs(x - 300) * 0.8 && y < 600) {
                // Your exact gray collar color matrix
                r = 0.480; g = 0.510; b = 0.550;
            }

            // --- THE PRINTER MATH CONVERSION ---
            // Turn the continuous shape calculations into physical screen integers
            int r_int = static_cast<int>(r * 255.0);
            int g_int = static_cast<int>(g * 255.0);
            int b_int = static_cast<int>(b * 255.0);

            // Print the mathematically constructed pixel to the file
            imageFile << r_int << " " << g_int << " " << b_int << "\n";
        }
    }

    imageFile.close();
    std::cout << "Success! Pure geometry has generated your portrait map in 'generated_face_by_math.ppm'\n";
    return 0;
}