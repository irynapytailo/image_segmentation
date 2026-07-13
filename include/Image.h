#pragma once

#include <string>
#include <vector>
#include "stb_image.h"
#include "stb_image_write.h"
#include <stdexcept>

class Image {
    public:
    Image(const Image&) = delete;
    Image& operator=(const Image&) = delete;
    Image(Image&&) = delete;
    Image& operator=(Image&&) = delete;
    Image(std::string filename, int desired_channels = 0);
    Image(std::string filename, std::vector<unsigned char> data, int width, int height, int channels);
    ~Image();
    int get_width();
    int get_height();
    int get_channels();
    unsigned char* data = nullptr;
    unsigned char pixel_grey(int x, int y);
    unsigned char* pixel_color(int x, int y);

private:
    int width, height, channels;

};
