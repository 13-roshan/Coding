#include <iostream>
#include <cmath>

#ifdef _WIN32
#include <windows.h>
#endif

// Farbrausch-style procedural math generator
// Uses coordinate hashing to determine shapes on the fly
inline char get_procedural_char(long long index) {
    double cx = (double)(index % 100000LL);
    double fract = sin(cx * 12.9898 + 78.233) * 43758.5453;
    float val = (float)(fract - floor(fract));

    if (val > 0.66f) return 'O';
    if (val > 0.33f) return 'X';
    return '.';
}

int main() {
    #ifdef _WIN32
    system("chcp 65001 > nul"); // UTF-8 support
    #endif

    const long long MAX_CAPACITY = 1000000000LL; // 1 Billion characters stored in math
    long long startIndex = 0;
    int countToDisplay = 0;

    std::cout << "=================================================\n";
    std::cout << "  FARBRAUSCH-STYLE 1-BILLION CHARACTER ENGINE    \n";
    std::cout << "  File Size: ~3 KB | Total Characters: 1,000,000,000\n";
    std::cout << "=================================================\n\n";

    std::cout << "Enter starting character index (0 to 999,999,999): ";
    std::cin >> startIndex;

    std::cout << "How many characters to display (e.g., 500)? ";
    std::cin >> countToDisplay;

    std::cout << "\n-------------------------------------------------\n";
    std::cout << "GENERATING CHARACTERS " << startIndex << " TO " << (startIndex + countToDisplay) << " INSTANTLY...\n";
    std::cout << "-------------------------------------------------\n\n";

    // Instant computation without loading or reading disk files
    for (int i = 0; i < countToDisplay; ++i) {
        long long currentIndex = startIndex + i;
        if (currentIndex >= MAX_CAPACITY) break;

        std::cout << get_procedural_char(currentIndex);

        // Format into rows of 50 characters for clean terminal view
        if ((i + 1) % 50 == 0) {
            std::cout << "\n";
        }
    }

    std::cout << "\n\n-------------------------------------------------\n";
    std::cout << "[SUCCESS] Calculated on the fly! Zero hard drive storage used.\n";
    return 0;
}