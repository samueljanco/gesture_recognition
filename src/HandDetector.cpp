//
//  HandDetector.cpp
//  GestureRecognition
//


#include "HandDetector.hpp"

/**
 Detects hand in the frame.
 */
void HandDetector::detect(FrameComponents& frame, const std::vector<cv::Scalar>& means){
    binarizeFrame(frame, means);
    frame.extractFeatures();
    
    if(_DEBUG){
        frame.drawFeatures(true, true);
    }
    
}

/**
 Performs multiple postprocessing operations on the binary frame.
 */
void HandDetector::postprocessImage(cv::Mat& binary_frame) {
    morphologyEx(binary_frame, binary_frame, cv::MORPH_OPEN, structuringElement);
    
    dilate(binary_frame, binary_frame, cv::Mat(), cv::Point(-1, -1), DILATATE_SIZE);
    
    medianBlur(binary_frame, binary_frame, MEDIAN_BLUR_SIZE);
    
    cv::filter2D(binary_frame, binary_frame, -1, kernel, cv::Point(-1, -1), 0, cv::BORDER_CONSTANT);
    
    cv::threshold(binary_frame, binary_frame, THRESHOLD_VALUE , MAX_COLOR_VAL, cv::THRESH_BINARY);
   
}
/**
Performs binarization od the input frame (frame.frame) besed on the input thresholds.
Loops over all thresholds and adds up binary frames.
Then applies series of postprocesing operacion on the binary frame.
 */
void HandDetector::binarizeFrame(FrameComponents& frame, const std::vector<cv::Scalar>& thresholds){
    
    frame.binary_frame = cv::Mat::zeros(frame.frame.size(), CV_8UC1);
    
    cv::Mat temp_frame;
    
    for(size_t i = 0; i < thresholds.size(); ++i){
        inRange(frame.frame,
                cv::Scalar(thresholds[i][0] - THRESHOLD_OFFSET), cv::Scalar(thresholds[i][0] + THRESHOLD_OFFSET),
                temp_frame);
        
        frame.binary_frame += temp_frame;
    }
    
    postprocessImage(frame.binary_frame);
    
}






