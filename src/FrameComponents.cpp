//
//  FrameComponents.cpp
//  GestureRecognition
//
//  Created by Samuel Janco on 28/03/2022.
//

#include "FrameComponents.hpp"

/**
 Finds all contour, then selects the largest one and stores it in contour.
 */
void FrameComponents::findLargestContour(const std::vector<std::vector<cv::Point>>& contours){
    
    if (contours.size() > 0){
   
        size_t largest_area = 0;
        size_t largest_contour_index = 0;
    
        for( size_t i = 0; i < contours.size(); i++ ){
            double area = contourArea(contours[i]);

            if( area > largest_area ){
                largest_area = area;
                largest_contour_index = i;
            }
        }
            
        std::vector<cv::Point> largest_contour = contours[largest_contour_index];
        contour = largest_contour;
        
    }
}

/**
 Finds convex hull point and uses it to find convexity defects.
 */
void FrameComponents::findConvexityDefects(){
    convexHull(contour, convex_hull_p, false, true);
    convexHull(contour, convex_hull_i, false, false);
    
    try {
        convexityDefects(contour, convex_hull_i, convexity_defects);
    }catch(cv::Exception e){
        std::cout << e.what() << std::endl;
    }
}

/**
 Finds the point with lowest y coordinate.
 */
void FrameComponents::getTopPoint(){
    for(auto point = contour.begin(); point < contour.end() ; ++point){
        
        if(top_point.y > point->y){
            top_point = *point;
        }
    }
}

/**
 Extracts the largest contour, the top point and the convexity defects from the frame.
 */
void FrameComponents::extractFeatures(){
    contour_frame = cv::Mat::zeros(frame.size(), CV_8UC3);
    cv::Scalar m = cv::mean(binary_frame);
    if(m[0] >= FRAME_MEAN_THRESHOLD){
        std::vector<std::vector<cv::Point>> contours;
        
        findContours(binary_frame, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_TC89_KCOS);
        
        top_point.y = frame.rows;
        
        findLargestContour(contours);
        
        if(contour.size() > 0){
            getTopPoint();
            findConvexityDefects();
        }
    }
}

/**
 Draws hand features in the frame.
 */
void FrameComponents::drawFeatures(bool draw_binary_frame, bool draw_convex_hull){
    if(draw_binary_frame){
        cvtColor(binary_frame, binary_frame, cv::COLOR_GRAY2RGB);
        contour_frame += binary_frame;
    }
    
    if(draw_convex_hull){
        std::vector<std::vector<cv::Point>> hull_vector{{convex_hull_p}};
        drawContours(contour_frame, hull_vector, 0, cv::Scalar(0,MAX_COLOR_VAL,MAX_COLOR_VAL), LINE_SIZE);
    }
}
