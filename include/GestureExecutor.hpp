//
//  GestureExecutor.hpp
//  GestureRecognition
//
//  Created by Samuel Janco on 22/04/2022.
//

#ifndef GestureExecutor_hpp
#define GestureExecutor_hpp

#include <stdio.h>
#include "Gestures.hpp"
#include <iostream>

class GestureExecutor{
public:
    void executeGesture(const Gesture& gesture);
private:
    void executeMuteUnmute();
    void executeVolumeUp();
    void executeVolumeDown();
    void executeBrightnessUp();
    void executeBrightnessDown();
    void executeAllTabsStart();
    void executeAllTabsSwitch();
    void executeAllTabsEnd();
};

#endif /* GestureExecutor_hpp */
