

#include "Image.h"
#include "Segmentation.h"



int main() {

    Image input("images/mask.png", 1);
    Image mask("images/color_mask.png");
    Segmentation segmentation(input, mask);


    return 0;
}