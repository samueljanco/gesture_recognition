//
//  GestureRecognitionApp.hpp
//  GestureRecognition
//
//  Created by Samuel Janco on 30/04/2022.
//

#ifndef GestureRecognitionApp_hpp
#define GestureRecognitionApp_hpp

#include <stdio.h>
#include "opencv2/imgproc.hpp"
#include "opencv2/highgui.hpp"
#include "opencv2/videoio.hpp"
#include "HandDetector.hpp"
#include "FaceRemover.hpp"
#include "SkinColorMeter.hpp"
#include "opencv2/opencv.hpp"
#include <iostream>
#include "GestureDecoder.hpp"
#include <ApplicationServices/ApplicationServices.h>
#include "GestureExecutor.hpp"
#include "FingerCounter.hpp"


class GestureRecognitionApp{
public:
    GestureRecognitionApp(bool debug) : _DEBUG(debug){};
    void start(const std::string& test_video);
    
private:
    
    const bool _DEBUG;
    
    constexpr static double INIT_THRESHOLD_1 = 225.4876923076923;
    constexpr static double INIT_THRESHOLD_2 = 235.69628205128205;
    
    bool quit = false;
    
    cv::VideoCapture cap;
    
    HandDetector hd{_DEBUG};
    
    FaceRemover fr;
    
    SkinColorMeter scm;
    
    FingerCounter fc{_DEBUG};
    
    GestureDecoder gd;
    
    GestureExecutor ge;
    
    std::vector<cv::Scalar> mean_value {cv::Scalar(INIT_THRESHOLD_1), cv::Scalar(INIT_THRESHOLD_2)};
    
    bool calibration = true;
    
    FrameComponents frame{_DEBUG};
    
    cv::Mat temp;
    
    Gesture g;
    
    void calibrate(cv::VideoCapture& cap);
    
    bool checkIdle();
    
    void getKeybordCommand();
    
    void displayAtomicGesture(const AtomicGesture& atomic_gesture);
    
    void preprocessForRecognition();
    
    void recognizeGesture();
    
    inline bool file_exists (const std::string& file_name) {return ( access( file_name.c_str(), F_OK ) != -1 );}
    
    
    
};


#endif /* GestureRecognitionApp_hpp */
