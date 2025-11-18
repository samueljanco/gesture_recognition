//
//  main.cpp
//  GestureRecognition
//



#include "GestureRecognitionApp.hpp"

int main(int argc, char* argv[])
{
    bool debug = true;
    GestureRecognitionApp app{debug};
    
    std::string test_video("");
    if(argc == 2) test_video = argv[1];
    app.start(test_video);
   
    return 0;
}

