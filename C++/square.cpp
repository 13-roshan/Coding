#include <iostream>
#include <cmath>

#ifdef _WIN32
#include <windows.h> // Provides Sleep() function for Windows
#include <conio.h>   // Used for console input handling
#endif

// Math generator: returns a pseudo-random value between 0 and 1
float generate_shape_math(long long x, long long y) {
    double cx = (double)(x % 100000);
    double cy = (double)(y % 100000);
    double fract = sin(cx * 12.9898 + cy * 78.233) * 43758.5453;
    return (float)(fract - floor(fract)); 
}

int main() {
    #ifdef _WIN32
    system("chcp 65001 > nul"); // UTF-8 support for unicode shape symbols
    #endif

    long long cameraX = 500000;
    long long cameraY = 500000;

    const int VIEW_WIDTH = 40;
    const int VIEW_HEIGHT = 15;

    int totalPrints = 0;
    
    // STEP 1: Ask how many times to print
    std::cout << "========================================\n";
    std::cout << "  DEMOSCENE INFINITE SHAPE ENGINE       \n";
    std::cout << "========================================\n";
    std::cout << "Enter the number of frames to render: ";
    std::cin >> totalPrints;

    // Clear prompt screen before rendering
    #ifdef _WIN32
    system("cls");
    #else
    std::cout << "\x1B[2J\x1B[H";
    #endif

    // STEP 2: Loop non-stop for the exact requested amount
    for (int currentPrint = 1; currentPrint <= totalPrints; ++currentPrint) {

        // Reset cursor to top-left for smooth updating (no terminal flicker)
        std::cout << "\x1B[H"; 

        std::cout << "--- DEMOSCENE INFINITE SHAPE ENGINE ---\n";
        std::cout << "Print Count: " << currentPrint << " / " << totalPrints << "\n";
        std::cout << "Camera X: " << cameraX << " | Y: " << cameraY << "  \n\n";

        // Render the 40x15 grid of shapes
        for (int y = 0; y < VIEW_HEIGHT; ++y) {
            for (int x = 0; x < VIEW_WIDTH; ++x) {
                long long worldX = cameraX + x;
                long long worldY = cameraY + y;

                float shapeValue = generate_shape_math(worldX, worldY);

                if (shapeValue > 0.66f) {
                    std::cout << "◯ "; // Circle
                } else if (shapeValue > 0.33f) {
                    std::cout << "□ "; // Square
                } else {
                    std::cout << ". "; // Dot
                }
            }
            std::cout << "\n";
        }

        // Shift camera position sideways each frame to animate movement
        cameraX++; 

        // Delay 40 milliseconds between prints (~25 FPS animation)
        #ifdef _WIN32
        Sleep(40);
        #endif
    }

    std::cout << "\n[SUCCESS] Completed rendering " << totalPrints << " frames!\n";
    return 0;
}