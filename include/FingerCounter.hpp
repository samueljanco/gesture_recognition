//
//  FingerCounter.hpp
//  GestureRecognition
//
//  Created by Samuel Janco on 24/04/2022.
//

#ifndef FingerCounter_hpp
#define FingerCounter_hpp

#include <stdio.h>
#include "opencv2/imgproc.hpp"
#include "opencv2/highgui.hpp"
#include "opencv2/videoio.hpp"
#include <iostream>
#include <deque>
#include "FrameComponents.hpp"
#include "AtomicGesture.hpp"

class FingerCounter{
public:
    std::deque<AtomicGesture> last_five{AtomicGesture::zero, AtomicGesture::zero, AtomicGesture::zero, AtomicGesture::zero, AtomicGesture::zero};
    std::vector<int> counter {0,0,0,0};
    
    FingerCounter(bool debug) : _DEBUG(debug){};
    void countFingers(FrameComponents& frame);
    AtomicGesture getFingerCount();
    
    
private:
    const bool _DEBUG;
    constexpr static int MIN_DEPTH = 50 ;
    constexpr static int FINGER_COUNT_OFFSET = 100;
    constexpr static int DEPTH_RATIO = 256;
    
    
    int countFingerTips(FrameComponents& frame);
    bool isZero(FrameComponents& frame);
    inline static bool compareByX(const cv::Point& a, const cv::Point& b){return a.x < b.x;}
    static double mesureDistance(const std::vector<cv::Point>& curve1, const std::vector<cv::Point>& curve2) {
        double max_distance = 0.0;

        for (const auto& p1 : curve1) {
            double min_distance = DBL_MAX;
            for (const auto& p2 : curve2) {
                double distance = norm(p1 - p2);
                if (distance < min_distance) {
                    min_distance = distance;
                }
            }
            if (min_distance > max_distance) {
                max_distance = min_distance;
            }
        }

        return max_distance;
    }
};


#endif /* FingerCounter_hpp */
