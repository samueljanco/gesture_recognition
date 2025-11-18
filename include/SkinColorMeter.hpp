//
//  SkinColorMeter.hpp
//  GestureRecognition
//

#ifndef SkinColorMeter_hpp
#define SkinColorMeter_hpp

#include <stdio.h>
#include "opencv2/imgproc.hpp"
#include "opencv2/highgui.hpp"
#include "opencv2/videoio.hpp"
#include <iostream>
#include <vector>
#include "AtomicGesture.hpp"
#include <filesystem>

namespace fs = std::filesystem;

using pair_of_points = std::pair<std::vector<cv::Point>,std::vector<cv::Point>>;
using contour_vector = std::vector<std::vector<cv::Point>>;


class SkinColorMeter{
public:
    SkinColorMeter();
    void loadFrame(cv::VideoCapture& cap);
    inline bool isEmptyFrame(){ return gray_frame.empty();}
    void mesureMeanColor();
    std::vector<cv::Scalar> getMeanColor();
    void closeWindow();
   
private:
    constexpr static int MAX_COLOR_VAL = 255;
    constexpr static int LINE_SIZE = 2;
    
    cv::Mat gray_frame;
    pair_of_points points = {
        {
            //palm
            cv::Point(180, 300),
            // index finger
            cv::Point(309, 140)
        },
        {
            //palm
             cv::Point(310, 360),
            // index finger
            cv::Point(319, 250)
        }
    };
    contour_vector hand_contour;
    std::vector<cv::Scalar> color_means;
    std::string hand_img_path = "../include/hand.png";
    
    void drawCalibrationRect();
    void calculateMeanColor();
    void previewCalibration();
    void drawHandPolygon();
    void shiftPoints(contour_vector& objects, const cv::Point& shift_by);
};

#endif /* SkinColorMeter_hpp */
