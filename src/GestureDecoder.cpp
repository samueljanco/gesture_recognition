//
//  GestureDecoder.cpp
//  GestureRecognition
//


#include "GestureDecoder.hpp"

/**
 Based on input atomic gesture decides which decoder method to call.
 */
Gesture GestureDecoder::decodeGesture(const cv::Point& top_point, const AtomicGesture& atomic_gesture){
    if(isInCooldown()){
        return Gesture::none;
    }
    
    switch (atomic_gesture) {
        case AtomicGesture::zero:
            return decodeAtomicZero();
        case AtomicGesture::one:
            return decodeAtomicOne(top_point);
        case AtomicGesture::two:
            return decodeAtomicTwo(top_point);
        case AtomicGesture::all:
            return decodeAtomicAll(top_point);
    }
    
}

/**
 Handles decoding for AtomicGesture::zero
 */
Gesture GestureDecoder::decodeAtomicZero(){

    if (switching){
        resetLastTwo();
        switching = false;
        cooldown_time = std::chrono::high_resolution_clock::now();
        return Gesture::end_tabs;
    }
    
    updateLastTwo(AtomicGesture::zero);
    return Gesture::none;
}

/**
 Handles decoding for AtomicGesture::one
 */
Gesture GestureDecoder::decodeAtomicOne(const cv::Point& top_point){
    
    if(switching){
        resetLastTwo();
        switching = false;
        cooldown_time = std::chrono::high_resolution_clock::now();
        return Gesture::end_tabs;
        
    }
    
    if (last_two.first == AtomicGesture::two && last_two.second == AtomicGesture::one){
        resetLastTwo();
        cooldown_time = std::chrono::high_resolution_clock::now();
        return Gesture::mute_unmute;
        
    }else if(last_two.first == AtomicGesture::zero){
        start_time = std::chrono::high_resolution_clock::now();
    }else if(last_two.first == AtomicGesture::one && last_two.second == AtomicGesture::zero && isInTime()){
        
        if(last_point.x - top_point.x > MOVE_GESTURE_THRESHOLD){
            
            updateLastTwo(AtomicGesture::one, true);
            last_point = top_point;
            cooldown_time = std::chrono::high_resolution_clock::now();
            return Gesture::volume_up;
            
        }else if(top_point.x - last_point.x > MOVE_GESTURE_THRESHOLD){
            
            updateLastTwo(AtomicGesture::one, true);
            last_point = top_point;
            cooldown_time = std::chrono::high_resolution_clock::now();
            return Gesture::volume_down;
        }
    }
    
    last_point = top_point;
    updateLastTwo(AtomicGesture::one);
    return Gesture::none;
}

/**
 Handles decoding for AtomicGesture::two
 */
Gesture GestureDecoder::decodeAtomicTwo(const cv::Point& top_point){
   
    if(last_two.first == AtomicGesture::zero || last_two.first == AtomicGesture::all || last_two.first == AtomicGesture::one){
        start_time = std::chrono::high_resolution_clock::now();
        
    }else if(last_two.first == AtomicGesture::two && last_two.second == AtomicGesture::zero && isInTime()){
    
        if(last_point.x - top_point.x > MOVE_GESTURE_THRESHOLD){
            
            updateLastTwo(AtomicGesture::two, true);
            last_point = top_point;
            cooldown_time = std::chrono::high_resolution_clock::now();
            return Gesture::brightness_up;
            
        }else if(top_point.x - last_point.x > MOVE_GESTURE_THRESHOLD){
    
            updateLastTwo(AtomicGesture::two, true);
            last_point = top_point;
            cooldown_time = std::chrono::high_resolution_clock::now();
            return Gesture::brightness_down;
       
        }
    }
    
    last_point = top_point;
    updateLastTwo(AtomicGesture::two);
    return Gesture::none;
}


/**
 Handles decoding for AtomicGesture::all
 */
Gesture GestureDecoder::decodeAtomicAll(const cv::Point& top_point){
        
    if(last_two.first == AtomicGesture::zero){
        
        updateLastTwo(AtomicGesture::all);
        switching = true;
        cooldown_time = std::chrono::high_resolution_clock::now();
        return Gesture::start_tabs;
        
    }else if(last_two.first == AtomicGesture::two && last_two.second == AtomicGesture::all && isInTime()){
        
        updateLastTwo(AtomicGesture::all);
        cooldown_time = std::chrono::high_resolution_clock::now();
        return Gesture::switch_tab;
        
    }
    
    return Gesture::none;
}

/**
 Updates state of last_two variable
 */
void GestureDecoder::updateLastTwo(const AtomicGesture& last, bool force){
    
    if(last_two.first != last || force){
        last_two.second = last_two.first;
    }
    
    last_two.first = last;
}

/**
 Resets the state of last_two variable
 */
void GestureDecoder::resetLastTwo(){
    last_two.first = AtomicGesture::zero;
    last_two.second = AtomicGesture::zero;
}

/**
 Decides if gesture still lasts
 */
bool GestureDecoder::isInTime(){
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now() - start_time);
    return duration.count() <= GESTURE_TIME_THRESHOLD;
}

/**
 Decides if cooldown still lasts
 */
bool GestureDecoder::isInCooldown(){
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now() - cooldown_time);
    return duration.count() <= COOLDOWN_TIME_THRESHOLD;
}


