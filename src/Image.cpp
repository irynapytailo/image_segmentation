
#include "Image.h"

Image::Image(std::string filename, int desired_channels) {
    data =
      stbi_load(filename.c_str(),
                &width,
                &height,
                &channels,
                desired_channels);

    if (!data)
        throw std::runtime_error("Cannot open image.");
}
Image::Image(std::string filename, std::vector<unsigned char> data, int width, int height, int channels) {
    stbi_write_png(
      filename.c_str(),
      width,
      height,
      channels,
      data.data(),
      width * channels
  );
}

Image::~Image()
{
    stbi_image_free(data);
}

int Image::get_width() {
    return width;
}
int Image::get_height() {
    return height;
}
int Image::get_channels() {
    return channels;
}

unsigned char Image::pixel_grey(int x, int y)
{
    return data[y * width + x];
}

unsigned char* Image::pixel_color(int x, int y)
{
    return &data[(y * width + x) * 4];
}