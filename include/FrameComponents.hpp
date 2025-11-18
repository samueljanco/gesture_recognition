//
//  FrameComponents.hpp
//  GestureRecognition
//
//  Created by Samuel Janco on 28/03/2022.
//

#ifndef FrameComponents_hpp
#define FrameComponents_hpp

#include <stdio.h>

#include <stdio.h>
#include "opencv2/imgproc.hpp"
#include "opencv2/highgui.hpp"
#include "opencv2/videoio.hpp"
#include <iostream>
#include <vector>

class FrameComponents{
    
public:
    FrameComponents(bool debug) : _DEBUG(debug){};
    
    cv::Mat contour_frame;
    cv::Mat frame;
    cv::Mat binary_frame;
    cv::Point top_point{0,0};
    cv::Point center_point{0,0};
    std::vector<cv::Point> convex_hull_p;
    std::vector<int> convex_hull_i;
    std::vector<cv::Vec4i> convexity_defects;
    std::vector<cv::Point> contour;
    std::vector<cv::Point> defects;
    
    void extractFeatures();
    
    void findLargestContour(const std::vector<std::vector<cv::Point>>& contours);
    
    void findConvexityDefects();
    void getTopPoint();
    void drawFeatures(bool draw_binary_frame, bool draw_convex_hull);

private:
    constexpr static int FRAME_MEAN_THRESHOLD = 5;
    constexpr static int MAX_COLOR_VAL = 255;
    constexpr static int LINE_SIZE = 3;
    const bool _DEBUG;
    
};

#endif /* FrameComponents_hpp */
