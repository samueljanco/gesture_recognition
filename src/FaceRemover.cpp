//
//  FaceRemover.cpp
//  GestureRecognition
//

#include "FaceRemover.hpp"


FaceRemover::FaceRemover(){
    fs::path path{__FILE__};
    fs::path hand_path{face_cascade_path};
    face_cascade.load(path.parent_path()/face_cascade_path);
}

/**
 Finds the biggest face in the frame and draws a black circle to cover it.
 */
void FaceRemover::removeFace(cv::Mat& frame){
    
    cv::Mat frame_gray;
    cvtColor( frame, frame_gray, cv::COLOR_BGR2GRAY );
    equalizeHist(frame_gray, frame_gray);
    
    std::vector<cv::Rect> faces;
    face_cascade.detectMultiScale( frame_gray, faces, FACE_CASCADE_SCALE_FACTOR, FACE_CASCADE_MIN_NEIGHBORS, 0|cv::CASCADE_SCALE_IMAGE, cv::Size(FACE_CASCADE_SIZE, FACE_CASCADE_SIZE));
    
    if(faces.size() > 0){
        int max_face_idx = 0;
        int max_face_height = 0;
        
        for ( size_t i = 0; i < faces.size(); ++i){
            if(faces[i].height > max_face_height){
                max_face_height = faces[i].height;
                max_face_idx = (int)i;
            }
        }
        
        cv::Point center( faces[max_face_idx].x + faces[max_face_idx].width/2, faces[max_face_idx].y + faces[max_face_idx].height/2 );
        
        ellipse(frame, center, cv::Size( faces[max_face_idx].width/ELLIPSE_SIZE_RATIO, faces[max_face_idx].height/ELLIPSE_SIZE_RATIO ), 0, 0, ELLIPSE_ANGLE, cv::Scalar( 0, 0, 0 ), cv::FILLED, ELLIPSE_LINE_TYPE );
    }
    
    
}
