//
//  HandDetector.hpp
//  GestureRecognition
//


#ifndef HandDetector_hpp
#define HandDetector_hpp

#include <stdio.h>
#include "opencv2/imgproc.hpp"
#include "opencv2/highgui.hpp"
#include "opencv2/videoio.hpp"
#include <iostream>
#include <vector>
#include "FrameComponents.hpp"


class HandDetector{
    
public:
    HandDetector(bool debug) : _DEBUG(debug){
        structuringElement = cv::getStructuringElement(cv::MORPH_ELLIPSE, {STRUCTURING_ELEMENT_SIZE,STRUCTURING_ELEMENT_SIZE});
        kernel = cv::Mat::zeros(KERNEL_SIZE_X, KERNEL_SIZE_Y, CV_8UC1);
        cv::rectangle(kernel, cv::Point(0, KERNEL_SIZE_X/2), cv::Point(KERNEL_SIZE_Y, KERNEL_SIZE_X), cv::Scalar(MAX_COLOR_VAL), -1);
    };
    void detect(FrameComponents& frame, const std::vector<cv::Scalar>& mean);
    
private:
    constexpr static int STRUCTURING_ELEMENT_SIZE = 5;
    constexpr static int KERNEL_SIZE_X = 120;
    constexpr static int KERNEL_SIZE_Y = 15;
    constexpr static int THRESHOLD_OFFSET = 20;
    constexpr static int MIN_COLOR_VAL = 0;
    constexpr static int MAX_COLOR_VAL = 255;
    constexpr static int DILATATE_SIZE = 3;
    constexpr static int MEDIAN_BLUR_SIZE = 7;
    constexpr static int THRESHOLD_VALUE = 50;
    const bool _DEBUG;
    
    cv::Mat structuringElement;
    cv::Mat kernel;
    void binarizeFrame(FrameComponents& frame, const std::vector<cv::Scalar>& thresholds);
    void postprocessImage(cv::Mat& binary_frame);
};

#endif /* HandDetector_hpp */
