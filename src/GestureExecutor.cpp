//
//  GestureExecutor.cpp
//  GestureRecognition
//
//  Created by Samuel Janco on 22/04/2022.
//

#include "GestureExecutor.hpp"


void GestureExecutor::executeGesture(const Gesture& gesture){
    
    switch(gesture){
        case Gesture::none:
            break;
        case Gesture::mute_unmute:
            std::cout << "mute" << std::endl;
            executeMuteUnmute();
            break;
        case Gesture::volume_up:
            std::cout << "vol up" << std::endl;
            executeVolumeUp();
            break;
        case Gesture::volume_down:
            std::cout << "vol down" << std::endl;
            executeVolumeDown();
            break;
        case Gesture::brightness_up:
            std::cout << "bright up" << std::endl;
            executeBrightnessUp();
            break;
        case Gesture::brightness_down:
            std::cout << "bright down" << std::endl;
            executeBrightnessDown();
            break;
        case Gesture::start_tabs:
            std::cout << "start tabs" << std::endl;
            executeAllTabsStart();
            break;
        case Gesture::switch_tab:
            std::cout << "switch tabs" << std::endl;
            executeAllTabsSwitch();
            break;
        case Gesture::end_tabs:
            std::cout << "end tabs" << std::endl;
            executeAllTabsEnd();
            break;
    };
     
}

void GestureExecutor::executeMuteUnmute(){
    #if defined(WIN32) || defined(_WIN32) || defined(__WIN32__) || defined(__NT__)

    std::system("powershell -Command \"$obj = new-object -com wscript.shell; $obj.SendKeys([char]173)\"");
    
    #elif __APPLE__
    
    std::system("if [ $(osascript -e 'output muted of (get volume settings)') = \"true\" ]; then osascript -e 'set volume without output muted'; else osascript -e 'set volume with output muted'; fi");
    
    #elif __linux__

    std::system("pactl set-sink-mute @DEFAULT_SINK@ toggle'");
    
    #endif
}

void GestureExecutor::executeVolumeUp(){
   
    #if defined(WIN32) || defined(_WIN32) || defined(__WIN32__) || defined(__NT__)

    std::system("powershell -Command \"$obj = new-object -com wscript.shell; $obj.SendKeys([char]175)\"");
    
    #elif __APPLE__

    std::system("osascript -e 'set volume output volume ((output volume of (get volume settings)) + 5)'");
    
    #elif __linux__
    
    std::system("gnome-terminal -x sh -c 'pactl set-sink-volume @DEFAULT_SINK@ +5'");
    
    #endif
}

void GestureExecutor::executeVolumeDown(){
   
    #if defined(WIN32) || defined(_WIN32) || defined(__WIN32__) || defined(__NT__)

    std::system("powershell -Command \"$obj = new-object -com wscript.shell; $obj.SendKeys([char]174)\"");
   
    #elif __APPLE__
    
    std::system("osascript -e 'set volume output volume ((output volume of (get volume settings)) - 1)'");

    #elif __linux__

    std::system("gnome-terminal -x sh -c 'pactl set-sink-volume @DEFAULT_SINK@ -5'");

    #endif
}

void GestureExecutor::executeBrightnessUp(){
    
    #if defined(WIN32) || defined(_WIN32) || defined(__WIN32__) || defined(__NT__)

    std::system("powershell -Command \"$brightness = (Get-Ciminstance -Namespace root/WMI -ClassName WmiMonitorBrightness).CurrentBrightness + 5; (Get-WmiObject -Namespace root/WMI -Class WmiMonitorBrightnessMethods).WmiSetBrightness(1,$brightness) \"");
    
    #elif __APPLE__

    std::system("osascript -e 'tell application \"System Events\" to key code 113'");
    
    #elif __linux__
    
    std::system("gnome-terminal -x sh -c 'brightness=$(xrandr --verbose --current | grep \"Brightness\" | awk '{print $2}' | head -n 1); brightness=$((brightness + 5)) ; display=$(xrandr | grep \" connected\" | cut -f1 -d \" \"); xrandr --output $display --brightness $brightness '");
    
    #endif
}

void GestureExecutor::executeBrightnessDown(){
       
    #if defined(WIN32) || defined(_WIN32) || defined(__WIN32__) || defined(__NT__)

    std::system("powershell -Command \"$brightness = (Get-Ciminstance -Namespace root/WMI -ClassName WmiMonitorBrightness).CurrentBrightness - 5; (Get-WmiObject -Namespace root/WMI -Class WmiMonitorBrightnessMethods).WmiSetBrightness(1,$brightness) \"");

    #elif __APPLE__

    std::system("osascript -e 'tell application \"System Events\" to key code 107'");
    
    #elif __linux__
    
    std::system("gnome-terminal -x sh -c 'brightness=$(xrandr --verbose --current | grep \"Brightness\" | awk '{print $2}' | head -n 1); brightness=$((brightness - 5)) ; display=$(xrandr | grep \" connected\" | cut -f1 -d \" \"); xrandr --output $display --brightness $brightness '") ;

    #endif
}

void GestureExecutor::executeAllTabsStart(){
    #if defined(WIN32) || defined(_WIN32) || defined(__WIN32__) || defined(__NT__)

    std::system("powershell -Command \"[void][System.Reflection.Assembly]::LoadWithPartialName('System.Windows.Forms'); [System.Windows.Forms.SendKeys]::SendWait('%{TAB}')\"");

    #elif __APPLE__
    
    std::system("osascript -e 'tell application \"System Events\" to key down command'");
    std::system("osascript -e  'tell application \"System Events\" to key code 48'");

    #elif __linux__
    
    std::system("gnome-terminal -x sh -c 'xdotool keydown alt; xdotool key tab'");

    #endif
    
}

void GestureExecutor::executeAllTabsSwitch(){
    #if defined(WIN32) || defined(_WIN32) || defined(__WIN32__) || defined(__NT__)

    std::system("powershell -Command \"[void][System.Reflection.Assembly]::LoadWithPartialName('System.Windows.Forms'); [System.Windows.Forms.SendKeys]::SendWait('%{TAB}')\"");

    #elif __APPLE__

    std::system("osascript -e  'tell application \"System Events\" to key code 48'");
    
    #elif __linux__

    std::system("gnome-terminal -x sh -c 'xdotool key tab'");

    #endif
    
}

void GestureExecutor::executeAllTabsEnd(){
    #if defined(WIN32) || defined(_WIN32) || defined(__WIN32__) || defined(__NT__)

    #elif __APPLE__

    std::system("osascript -e 'tell application \"System Events\" to key up command'");

    #elif __linux__

    std::system("gnome-terminal -x sh -c 'xdotool keyup alt'");

    #endif
    
}
