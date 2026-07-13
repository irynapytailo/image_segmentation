#pragma once
#include <map>
#include "Image.h"
#include <iostream>
struct Segment
{
    int x_begin;
    int x_end;
    std::map<std::tuple<int,int,int, int>, int> histogram;
    bool visited = false;
};

class Segmentation {
    public:
    Segmentation(Image & , Image& );
    Image & image_for_segm;
    Image & image_color_mask;

private:
    std::vector<std::vector<Segment>> segments_all;
    int threshold = 200;
    void foo(Segment &seg, int y, int height ,  std::vector<std::vector<Segment>> &segments, std::map<int, std::vector<Segment>> &block);
    void find_segments_in_row();
    std::vector<std::map<int, std::vector<Segment>>> ready_to_use_segments;
    std::vector<std::tuple<int,int,int, int>> all_colors;
    void find_block_color();
    void build_blocks();
    void write_image();
};

