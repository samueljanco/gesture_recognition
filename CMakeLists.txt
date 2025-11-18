cmake_minimum_required(VERSION 3.0)

project( gesture_recognition )

find_package(OpenCV REQUIRED)

include_directories( ${OpenCV_INCLUDE_DIRS} ${CMAKE_CURRENT_SOURCE_DIR}/include )

add_executable(gesture_recognition src/main.cpp 
src/FaceRemover.cpp 
src/FingerCounter.cpp 
src/FrameComponents.cpp 
src/GestureDecoder.cppsrc/GestureRecognitionApp.cppsrc/HandDetector.cppsrc/SkinColorMeter.cpp
src/GestureExecutor.cpp)

target_link_libraries(gesture_recognition ${OpenCV_LIBS})

