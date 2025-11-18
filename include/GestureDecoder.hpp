//
//  GestureDecoder.hpp
//  GestureRecognition
//

#ifndef GestureDecoder_hpp
#define GestureDecoder_hpp

#include <stdio.h>
#include <utility>
#include <iostream>
#include "FrameComponents.hpp"
#include "Gestures.hpp"
#include "AtomicGesture.hpp"
#include "opencv2/opencv.hpp"

class GestureDecoder{
    
public:
    
    cv::Point last_point{0,0};
    Gesture decodeGesture(const cv::Point& top_point, const AtomicGesture& atomic_gesture);

private:
    
    constexpr static int GESTURE_TIME_THRESHOLD = 2000;
    constexpr static int COOLDOWN_TIME_THRESHOLD = 1000;
    constexpr static int MOVE_GESTURE_THRESHOLD = 100;
    
    int last_index_lenght = 0;
    std::pair<AtomicGesture,AtomicGesture> last_two {AtomicGesture::zero, AtomicGesture::zero} ;
    Gesture last_gesture = Gesture::none;
    std::chrono::steady_clock::time_point start_time;
    std::chrono::steady_clock::time_point cooldown_time;
    bool switching = false;
 
    void updateLastTwo(const AtomicGesture& last, bool force = false);
    bool isInTime();
    bool isInCooldown();
    void resetLastTwo();
    Gesture decodeAtomicZero();
    Gesture decodeAtomicOne(const cv::Point& top_point);
    Gesture decodeAtomicTwo(const cv::Point& top_point);
    Gesture decodeAtomicAll(const cv::Point& top_point);
    
};

#endif /* GestureDecoder_hpp */
