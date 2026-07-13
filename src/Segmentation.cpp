
#include "Segmentation.h"

Segmentation::Segmentation(Image & img_segm, Image & img_mask): image_for_segm(img_segm), image_color_mask(img_mask) {
    if (image_for_segm.get_height() != image_color_mask.get_height()) {
        throw std::runtime_error("Image size mismatch");
    }
    if (image_for_segm.get_width() != image_color_mask.get_width()) {
        throw std::runtime_error("Image size mismatch");
    }
    find_segments_in_row();
    build_blocks();
    find_block_color();
    write_image();
}


void Segmentation::foo(Segment &seg, int y, int height ,  std::vector<std::vector<Segment>> &segments, std::map<int, std::vector<Segment>> &block)
{
    std::vector<int> lower_upper_rows;
    if ((y - 1) >= 0 && (y-1) < height) lower_upper_rows.push_back(y-1);
    if (y + 1 < height) lower_upper_rows.push_back(y+1);
    for (auto & row: lower_upper_rows)
    {
        for (int x = 0; x < segments[row].size(); x++) {
            if (segments[row][x].visited == true) continue;
            if (segments[row][x].x_begin > seg.x_end) break;
            if (segments[row][x].x_end < seg.x_begin) continue;
            int left = std::max(seg.x_begin, segments[row][x].x_begin);
            int right = std::min(seg.x_end, segments[row][x].x_end);
            if (left <= right) {
                segments[row][x].visited = true;
                block[row].push_back(segments[row][x]);
                seg.visited = true;
                foo(segments[row][x], row, height, segments, block);
            }
        }
    }
}

void Segmentation::find_segments_in_row() {
    int end = 0;

    for (int y = 0; y < image_for_segm.get_height(); y++) {
        std::vector<Segment> segments_per_row;
        for (int x = 0; x < image_for_segm.get_width(); x++)
        {
            unsigned char value = image_for_segm.pixel_grey(x, y);
            bool black = value <= threshold;

            if (black) {
                if (end != x) {
                    Segment seg {end, x-1};
                    unsigned char* pixel = image_color_mask.pixel_color(x, y);

                    unsigned char r = pixel[0];
                    unsigned char g = pixel[1];
                    unsigned char b = pixel[2];
                    unsigned char a = pixel[3];

                    std::tuple<int,int,int, int> tup = {r, g, b, a};
                    seg.histogram[tup]++;
                    segments_per_row.push_back(seg);
                    end = x;
                    while (end < image_for_segm.get_width() && image_for_segm.pixel_grey(end, y) <= 200)
                    {
                        end++;
                    }

                    x = end;
                }

                else {
                    end ++;
                    while (end < image_for_segm.get_width() && image_for_segm.pixel_grey(end, y)  <= 200)
                    {
                        end++;
                    }
                    x  = end;
                }

            }
        }

        if (end < image_for_segm.get_width()) {

            Segment seg {end, image_for_segm.get_width()-1};

            for (int i = end; i <= image_for_segm.get_width()-1; i++)
            {  unsigned char* pixel =image_color_mask.pixel_color(i, y);

                unsigned char r = pixel[0];
                unsigned char g = pixel[1];
                unsigned char b = pixel[2];
                unsigned char a = pixel[3];

                std::tuple<int,int,int, int> tup = {r, g, b, a};
                seg.histogram[tup]++;
            }
            segments_per_row.push_back(seg);
        }

        segments_all.push_back(segments_per_row);
        end = 0;
    }
}

void Segmentation::build_blocks() {
    ready_to_use_segments.reserve(segments_all.size());

    for (int y = 0; y <= segments_all.size(); y++) {
        for (int x = 0; x < segments_all[y].size(); x++) {
            //збірка блока
            if (segments_all[y][x].visited == true) continue;
            std::map<int, std::vector<Segment>> one_block;
            one_block[y].push_back(segments_all[y][x]);
            foo(segments_all[y][x], y, image_for_segm.get_height(), segments_all, one_block);
            ready_to_use_segments.push_back(std::move(one_block));
        }
    }
}

void Segmentation::find_block_color() {
    std::vector<unsigned char> out(image_for_segm.get_width() * image_for_segm.get_height() * 4, 0);
    for (const auto& block : ready_to_use_segments) {
        std::map<std::tuple<int,int,int, int>, int> colors;

        for (const auto& [row, segments] : block) {
            for (const auto& seg : segments) {
                for (const auto& [key, value] : seg.histogram) colors[key] += value;
            }
        }

        std::tuple<int,int,int, int> maxKey= {1, 1, 1, 1  };
        int maxValue = std::numeric_limits<int>::min();

        for (const auto& [key, value] : colors)
        {
            if (value > maxValue)
            {
                maxValue = value;
                maxKey = key;
            }
        }
        all_colors.push_back(maxKey);

    }
}


void Segmentation::write_image() {
    std::vector<unsigned char> out(image_for_segm.get_width() * image_for_segm.get_height() * image_color_mask.get_channels());
    std::cout << image_color_mask.get_channels() << std::endl;
    for (int i = 0; i < ready_to_use_segments.size(); i++)
    {

        for (const auto& [row, segments] : ready_to_use_segments[i])
        {

            for (const auto& seg : segments) {


                for (int x = seg.x_begin; x <= seg.x_end; ++x)
                {
                    int idx = (row * image_for_segm.get_width() + x) * 4;

                    out[idx + 0] = std::get<0>(all_colors[i]);
                    out[idx + 1] = std::get<1>(all_colors[i]);
                    out[idx + 2] = std::get<2>(all_colors[i]);
                    out[idx + 3] = std::get<3>(all_colors[i]);
                }
            }
        }
    }

   int ok =  stbi_write_png(
    "result/result.png",
    image_for_segm.get_width(),
    image_for_segm.get_height(),
    image_color_mask.get_channels(),
    out.data(),
    image_for_segm.get_width() * image_color_mask.get_channels()
);


}
