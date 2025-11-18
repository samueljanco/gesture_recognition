//
//  FingerCounter.cpp
//  GestureRecognition
//
//  Created by Samuel Janco on 24/04/2022.
//

#include "FingerCounter.hpp"
#include <string>

/**
 Returns  most frequent finger count from last 5 frames.
 */
AtomicGesture FingerCounter::getFingerCount(){
    
    counter = {0,0,0,0};
    
    for (int i = 0; i < last_five.size(); ++i) {
        switch (last_five[i]) {
            case AtomicGesture::zero :
                ++counter[0];
                break;
            case AtomicGesture::one :
                ++counter[1];
                break;
            case AtomicGesture::two :
                ++counter[2];
                break;
            case AtomicGesture::all :
                ++counter[3];
                break;
            default:
                break;
        }
    }
    
    int max_element_index = (int)(std::max_element(counter.begin(),counter.end()) - counter.begin());
    
    
    
    return (AtomicGesture) max_element_index;
}

/**
 Counts number of fingers in the frame and stores it in last_five deque
 */
void FingerCounter::countFingers(FrameComponents& frame){

    int finger_count = countFingerTips(frame);
    
    last_five.pop_front();
    if(finger_count == 0){
        
        last_five.push_back(AtomicGesture::zero);
        
    } else if(finger_count  == 1){
        
        last_five.push_back(AtomicGesture::one);
        
    }else if(finger_count == 2){
        
        last_five.push_back(AtomicGesture::two);
        
    }else{
        
        last_five.push_back(AtomicGesture::all);
        
    }
}

/**
 Counts the convexity defects of the hand contour that meets criteria to be considered as finger tips
 */
int FingerCounter::countFingerTips(FrameComponents& frame){
    // TODO: try to find defects of convex hull 
    int finger_count = 0;
    frame.defects.clear();
    for( auto d = frame.convexity_defects.begin(); d < frame.convexity_defects.end(); ++d){
        cv::Vec4i& v = *d;
        
        float depth = v[3] / DEPTH_RATIO;
        
        if (depth > MIN_DEPTH){
           
            int start_idx = v[0];
            cv::Point start_point = frame.contour[start_idx];
            
            if(start_point.y < frame.top_point.y + FINGER_COUNT_OFFSET){
               
                
                circle(frame.contour_frame, start_point, 3, cv::Scalar(255,0,255), 3);
                frame.defects.push_back(start_point);
                ++finger_count;
            }
        }
    }
    
    return finger_count;
}
