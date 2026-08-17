#include <iostream>
#include <vector>
#include <cstdlib>
#include <arm_neon.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

inline void safeFreeImage(unsigned char * img) {
    if (img) stbi_image_free(img);
}

void neon_xor_16bytes(const unsigned char * a, const unsigned char * b, unsigned char * dest) {
    uint8x16_t vec_a = vld1q_u8(a);
    uint8x16_t vec_b = vld1q_u8(b);
    uint8x16_t vec_dest = veorq_u8(vec_a, vec_b);
    
    vst1q_u8(dest, vec_dest);
}

int main(int argc, char * argv[]) {
    
    if (argc != 3) {
        std::cerr << "Invalid argument(s). Usage: ./pngXOR <filename1>.png <filename2>.png" << std::endl;
        
        return EXIT_FAILURE;
    }
    
    int w1, h1, ch1, w2, h2, ch2;
    
    const int exportChNum = 3;
    unsigned char * img1 = stbi_load(argv[1], &w1, &h1, &ch1, exportChNum);
    unsigned char * img2 = stbi_load(argv[2], &w2, &h2, &ch2, exportChNum);
    
    if (!img1 || !img2) {
        std::cerr << "Failed to load image." << std::endl;
        
        safeFreeImage(img1);
        safeFreeImage(img2);
        
        // Does this part usable? if program terminated, it will be freed.
        
        return EXIT_FAILURE;
    }
    
    if (w1 != w2 || h1 != h2) {
        std::cerr << "Image dimensions do not match." << std::endl;
        
        safeFreeImage(img1);
        safeFreeImage(img2);
        
        return EXIT_FAILURE;
    }
    
    std::size_t totalBytes = static_cast<std::size_t>(w1) * h1 * exportChNum;
    std::vector<unsigned char> result(totalBytes);
    
    
    // MARK: - XOR
    std::size_t it;
    for (it = 0; it + 16 <= totalBytes; it += 16) {
        neon_xor_16bytes(img1 + it, img2 + it, result.data() + it);
    }
    
    for (; it < totalBytes; ++it) {
        result[it] = img1[it] ^ img2[it];
    }
    
    // MARK: - EXPORT
    
    int stride = w1 * exportChNum;
    const char * outputFile = "ResultImage.png";
    
    if (stbi_write_png(outputFile, w1, h1, exportChNum, result.data(), stride)) {
        std::cout << "Successfully exported the XORed image." << std::endl;
        
        safeFreeImage(img1);
        safeFreeImage(img2);
        
        return EXIT_SUCCESS;
        
    } else {
        std::cerr << "Failed to export the XORed image." << std::endl;
        
        safeFreeImage(img1);
        safeFreeImage(img2);
        
        return EXIT_FAILURE;
    }
    
    safeFreeImage(img1);
    safeFreeImage(img2);
    
    std::cerr << "Unexpected behavior!!" << std::endl;
    return EXIT_FAILURE;
}
