//
//  FaceRemover.hpp
//  GestureRecognition
//

#ifndef FaceRemover_hpp
#define FaceRemover_hpp

#include "opencv2/imgproc.hpp"
#include "opencv2/highgui.hpp"
#include "opencv2/videoio.hpp"
#include "opencv2/opencv.hpp"
#include <iostream>
#include <filesystem>

namespace fs = std::filesystem;

class FaceRemover{
public:
    FaceRemover();
    void removeFace(cv::Mat& frame);
    
    
private:
    static constexpr double FACE_CASCADE_SCALE_FACTOR = 1.1;
    static constexpr int FACE_CASCADE_MIN_NEIGHBORS = 2;
    static constexpr int FACE_CASCADE_SIZE = 30;
    static constexpr double ELLIPSE_SIZE_RATIO = 1.2;
    static constexpr int ELLIPSE_ANGLE = 360;
    static constexpr int ELLIPSE_LINE_TYPE = 4;
    cv::CascadeClassifier face_cascade;
    std::string face_cascade_path = "../include/haarcascade_frontalface_alt.xml";
    
    
    
};

#endif /* FaceRemover_hpp */
