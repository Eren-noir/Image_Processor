#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image.h"
#include "stb_image_write.h"

// Structure to represent an RGB pixel
typedef struct {
    unsigned char r, g, b;
} RGBPixel;

// Function to convert RGB to grayscale
void rgb_to_grayscale(unsigned char *image, int width, int height, int channels) {
    for (int i = 0; i < width * height * channels; i += channels) {
        // Using the luminance method for grayscale conversion
        unsigned char gray = (unsigned char)(0.299 * image[i] + 0.587 * image[i + 1] + 0.114 * image[i + 2]);
        image[i] = gray;     // Red channel
        image[i + 1] = gray; // Green channel  
        image[i + 2] = gray; // Blue channel
    }
}

// Function to apply saturation filter
void apply_saturation_filter(unsigned char *image, int width, int height, int channels, float saturation_factor) {
    for (int i = 0; i < width * height * channels; i += channels) {
        // Convert RGB to HSL would be better, but for simplicity we'll use a basic approach
        float r = image[i] / 255.0f;
        float g = image[i + 1] / 255.0f;
        float b = image[i + 2] / 255.0f;
        
        // Simple saturation adjustment
        float avg = (r + g + b) / 3.0f;
        
        r = avg + (r - avg) * saturation_factor;
        g = avg + (g - avg) * saturation_factor;
        b = avg + (b - avg) * saturation_factor;
        
        // Clamp values to [0, 1]
        r = fmaxf(0.0f, fminf(1.0f, r));
        g = fmaxf(0.0f, fminf(1.0f, g));
        b = fmaxf(0.0f, fminf(1.0f, b));
        
        image[i] = (unsigned char)(r * 255);
        image[i + 1] = (unsigned char)(g * 255);
        image[i + 2] = (unsigned char)(b * 255);
    }
}

// Function to apply hue shift (simplified version)
void apply_hue_shift(unsigned char *image, int width, int height, int channels, float hue_shift) {
    for (int i = 0; i < width * height * channels; i += channels) {
        float r = image[i] / 255.0f;
        float g = image[i + 1] / 255.0f;
        float b = image[i + 2] / 255.0f;
        
        // Simple hue rotation (this is a simplified approach)
        // A proper implementation would convert to HSL and rotate hue
        float max_val = fmaxf(r, fmaxf(g, b));
        float min_val = fminf(r, fminf(g, b));
        float delta = max_val - min_val;
        
        if (delta > 0) {
            // Adjust colors based on hue shift
            float temp;
            if (hue_shift > 0.5f) {
                // Shift towards red/blue
                temp = r;
                r = g;
                g = b;
                b = temp;
            } else if (hue_shift > 0.0f) {
                // Shift towards green/red
                temp = g;
                g = r;
                r = b;
                b = temp;
            }
        }
        
        image[i] = (unsigned char)(fminf(255, r * 255));
        image[i + 1] = (unsigned char)(fminf(255, g * 255));
        image[i + 2] = (unsigned char)(fminf(255, b * 255));
    }
}

// Function to apply red tint filter
void apply_red_tint(unsigned char *image, int width, int height, int channels, float strength) {
    for (int i = 0; i < width * height * channels; i += channels) {
        // Boost red channel
        int new_red = image[i] + (255 - image[i]) * strength;
        image[i] = (unsigned char)fmin(255, new_red);
        
        // Reduce other channels slightly
        image[i + 1] = (unsigned char)(image[i + 1] * (1.0f - strength * 0.3f));
        image[i + 2] = (unsigned char)(image[i + 2] * (1.0f - strength * 0.3f));
    }
}

// Function to display image info
void display_image_info(const char *filename, int width, int height, int channels) {
    printf("Image: %s\n", filename);
    printf("Dimensions: %d x %d\n", width, height);
    printf("Channels: %d\n", channels);
    printf("------------------------\n");
}

// Function to save images with different processing
void process_and_save_images(const char *input_path, const char *output_dir) {
    int width, height, channels;
    
    // Load the original image
    unsigned char *image = stbi_load(input_path, &width, &height, &channels, 0);
    if (!image) {
        printf("Error: Could not load image %s\n", input_path);
        return;
    }
    
    if (channels < 3) {
        printf("Error: Image must have at least 3 channels (RGB)\n");
        stbi_image_free(image);
        return;
    }
    
    printf("Processing image...\n");
    display_image_info(input_path, width, height, channels);
    
    // Create copies for different processing
    unsigned char *grayscale_img = malloc(width * height * channels);
    unsigned char *saturated_img = malloc(width * height * channels);
    unsigned char *tinted_img = malloc(width * height * channels);
    
    if (!grayscale_img || !saturated_img || !tinted_img) {
        printf("Error: Memory allocation failed\n");
        stbi_image_free(image);
        free(grayscale_img);
        free(saturated_img);
        free(tinted_img);
        return;
    }
    
    // Copy original image data
    memcpy(grayscale_img, image, width * height * channels);
    memcpy(saturated_img, image, width * height * channels);
    memcpy(tinted_img, image, width * height * channels);
    
    // Apply different filters
    printf("1. Converting to grayscale...\n");
    rgb_to_grayscale(grayscale_img, width, height, channels);
    
    printf("2. Applying saturation filter...\n");
    apply_saturation_filter(saturated_img, width, height, channels, 1.8f); // Increase saturation
    
    printf("3. Applying red tint filter...\n");
    apply_red_tint(tinted_img, width, height, channels, 0.4f); // Red tint
    
    // Save processed images
    char output_path[256];
    
    // Save original (as reference)
    snprintf(output_path, sizeof(output_path), "%s/original.jpg", output_dir);
    stbi_write_jpg(output_path, width, height, channels, image, 90);
    
    // Save grayscale
    snprintf(output_path, sizeof(output_path), "%s/grayscale.jpg", output_dir);
    stbi_write_jpg(output_path, width, height, channels, grayscale_img, 90);
    
    // Save saturated
    snprintf(output_path, sizeof(output_path), "%s/saturated.jpg", output_dir);
    stbi_write_jpg(output_path, width, height, channels, saturated_img, 90);
    
    // Save tinted
    snprintf(output_path, sizeof(output_path), "%s/red_tint.jpg", output_dir);
    stbi_write_jpg(output_path, width, height, channels, tinted_img, 90);
    
    printf("\nProcessing complete!\n");
    printf("Saved images to: %s/\n", output_dir);
    printf("- original.jpg (original image)\n");
    printf("- grayscale.jpg (grayscale conversion)\n");
    printf("- saturated.jpg (increased saturation)\n");
    printf("- red_tint.jpg (red tint filter)\n");
    
    // Cleanup
    stbi_image_free(image);
    free(grayscale_img);
    free(saturated_img);
    free(tinted_img);
}

int main() {
    printf("=== Image Processing Program ===\n\n");
    
    // You need to provide the path to your input image
    const char *input_image = "input.jpg";  // Change this to your image path
    const char *output_directory = "output";
    
    // Check if input file exists
    FILE *file = fopen(input_image, "r");
    if (!file) {
        printf("Error: Input image '%s' not found!\n", input_image);
        printf("Please place an image named 'input.jpg' in the same directory.\n");
        return 1;
    }
    fclose(file);
    
    // Create output directory (you might need to create this manually on some systems)
    system("mkdir -p output");
    
    // Process the image
    process_and_save_images(input_image, output_directory);
    
    printf("\nAll operations completed successfully!\n");
    
    return 0;
}