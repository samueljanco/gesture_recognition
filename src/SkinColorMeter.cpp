//
//  SkinColorMeter.cpp
//  GestureRecognition
//


#include "SkinColorMeter.hpp"

SkinColorMeter::SkinColorMeter(){
    fs::path path{__FILE__};
    fs::path hand_path{hand_img_path};
    
    cv::Mat image = cv::imread(path.parent_path() / hand_path, cv::IMREAD_GRAYSCALE);
    resize(image, image, cv::Size(430, 450), cv::INTER_LINEAR);
    cv::findContours(image, hand_contour,  cv::RETR_LIST, cv::CHAIN_APPROX_SIMPLE);
    shiftPoints(hand_contour, cv::Point(50,50));
}

/**
 Mesures mean color of calibration rectangles and previews them.
 */
void SkinColorMeter::mesureMeanColor(){
    calculateMeanColor();
    previewCalibration();
    
}

/**
 Return means of calibration rectangels.
 */
std::vector<cv::Scalar> SkinColorMeter::getMeanColor(){
    return color_means;
}

/**
 Converts frame to grayscale and loops over all calibration rectangles in the frame, calculates its means and stores the means in color_means.
 */
void SkinColorMeter::calculateMeanColor(){
    cvtColor(gray_frame, gray_frame ,cv::COLOR_BGR2GRAY);
    
    color_means.clear();
    
    for(size_t i = 0; i < points.first.size(); ++i ){
        cv::Rect roi(points.first[i], points.second[i]);
        cv::Mat croppedImage = gray_frame(roi);
        color_means.push_back(mean(croppedImage));
    }
    
}

/**
 Draws calibration rectangles on the rgb frame.
 */
void SkinColorMeter::drawCalibrationRect(){
    for(size_t i = 0; i < points.first.size(); ++i ){
        rectangle(gray_frame, points.first[i], points.second[i],
                  cv::Scalar(0),
                  LINE_SIZE, cv::LINE_4);
    }
}

/**
 Draw calibrations rectangles and hand contour.
 Finally previews the gray_frame for calibration.
 */
void SkinColorMeter::previewCalibration(){
    drawCalibrationRect();
    
    drawContours(gray_frame, hand_contour, -1, cv::Scalar(MAX_COLOR_VAL), LINE_SIZE);
    
    cv::imshow("Skin Color Calibration", gray_frame);
}

void SkinColorMeter::closeWindow(){
    cv::destroyWindow("Skin Color Calibration");
}

/**
 Loads the current frame.
 */
void SkinColorMeter::loadFrame(cv::VideoCapture& cap){
    cap >> gray_frame;
}

/**
 Helper function that shifts points of objects.
 */
void SkinColorMeter::shiftPoints(contour_vector& objects, const cv::Point& shift_by){
    for (auto& object : objects){
        for (auto& point : object){
            point += shift_by;
        }
    }
}
