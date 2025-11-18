//
//  GestureRecognitionApp.cpp
//  GestureRecognition
//
//  Created by Samuel Janco on 30/04/2022.
//

#include "GestureRecognitionApp.hpp"


void GestureRecognitionApp::start(const std::string& test_video){
    
    // test if test file exists
    if(test_video != "" && !file_exists(test_video)) return;
    
    if(test_video != ""){
        // test mode
        calibration = false;
        cap = cv::VideoCapture(test_video);
    }else{
        // classic mode
        cap = cv::VideoCapture(0);
    }
    
    // main loop
    while (!quit) {
        if(calibration && test_video == ""){
            // calibration
            calibrate(cap);
            
        }else{
            // gesture recognition
            
            cap >> temp;
            if(temp.empty()){
                break;
            }
            frame.frame = temp;
            
            preprocessForRecognition();
            
            if(!checkIdle()){
                
                recognizeGesture();
            }
            
            if(_DEBUG){
                cv::imshow("Debug window", frame.contour_frame);
            }
            
            ge.executeGesture(g);

        }
        
        getKeybordCommand();
        
    }
    
    cv::destroyAllWindows();
}

void GestureRecognitionApp::displayAtomicGesture(const AtomicGesture& atomic_gesture){
    std::string str = "atomic gesture: ";
    
    switch (atomic_gesture) {
        
        case AtomicGesture::zero:
            str.append("zero");
            break;
        case AtomicGesture::one:
            str.append("one");
            break;
        case AtomicGesture::two:
            str.append("two");
            break;
        case AtomicGesture::all:
            str.append("all");
            break;
        default:
            str.append("none");
            break;
    }
    
    cv::putText(frame.contour_frame,
                str ,cv::Point(50,50),cv::FONT_HERSHEY_DUPLEX,1,cv::Scalar(0,255,0),2,false);
}

/**
 Handles the calibration process
 */
void GestureRecognitionApp::calibrate(cv::VideoCapture& cap){
    scm.loadFrame(cap);
    if(scm.isEmptyFrame()){
        quit = true;
    }
    
    scm.mesureMeanColor();
    mean_value = scm.getMeanColor();
    
}

/**
 Checks if application should switch to idle mode
 */
bool GestureRecognitionApp::checkIdle(){
    cv::Scalar m = mean(frame.binary_frame);
    if(m[0] < 5){
        
        g  =  Gesture::none;
        return true;
    }
    return false;
}

/**
 Handles the input from users keyboard
 */
void GestureRecognitionApp::getKeybordCommand(){
    char key = (char) cv::waitKey(30);
    if (key == 'c'){
        if(calibration){
            calibration = false;
            scm.closeWindow();
        }else{
            calibration = true;
            
        }
    }else if(key == 'q'){
        quit = true;
    }
}

/**
 Handles gesture recognition part of the process.
 */
void GestureRecognitionApp::recognizeGesture(){
    
    fc.countFingers(frame);
    AtomicGesture ag = fc.getFingerCount();
    
    g = gd.decodeGesture(frame.top_point,  ag);
    
    if(_DEBUG){
        displayAtomicGesture(ag);
    }
}

/**
 Handles frame preprocessing such as face removal and binarization.
 */
void GestureRecognitionApp::preprocessForRecognition(){
    fr.removeFace(frame.frame);
    
    cvtColor(frame.frame, frame.frame ,cv::COLOR_BGR2GRAY);
    
    hd.detect(frame, mean_value);
}
