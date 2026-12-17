#include <iostream>
#include "engine.h"
#include <opencv2/opencv.hpp>

using namespace core;
int main(int argc, char** argv)
{
    if (argc < 3) {
        std::cout << "usage: " << argv[0] << " <models_dir> <image_path> [output_path]" << std::endl;
        return 1;
    }
    const char* root_path = argv[1];
    const std::string output_path = argc > 3 ? argv[3] : "../images/output.jpg";
    std::vector<FaceInfo> faces;
    std::vector<PoseValue> posevalues;
    std::vector<ScaleInfo> scalesinfo;
    cv::Mat image = cv::imread(argv[2]);
    if (image.empty()) {
        std::cout << "cannot read image: " << argv[2] << std::endl;
        return 1;
    }
    //
    inference::HeadPoseEngine engine;
    if (engine.LoadModel(root_path) != 0) {
        return 1;
    }
    engine.DetectFace(image, &faces);
    if (faces.empty()) {
        std::cout << "no face found." << std::endl;
        return 0;
    }
    double start_estimate = static_cast<double>(cv::getTickCount());
    engine.Predict(image, faces, &posevalues, &scalesinfo);
    double end_estimate = static_cast<double>(cv::getTickCount());
    double time = (end_estimate-start_estimate)/cv::getTickFrequency() * 1000;
    std::cout << "Time Head Pose Estimate: " << time << std::endl;
    //
    int tdx_ = static_cast<int>((scalesinfo[0].x_min + scalesinfo[0].x_max) / 2);
    int tdy_ = static_cast<int>((scalesinfo[0].y_min + scalesinfo[0].y_max) / 2);
    int size_ = static_cast<int>(scalesinfo[0].box_heigh/2);
    float v_yaw = posevalues[0].yaw, v_pitch = posevalues[0].pitch, v_roll = posevalues[0].roll;
    draw_axis(image, v_yaw, v_pitch, v_roll, tdx_, tdy_, size_);

    cv::putText(image, "yaw: "+std::to_string(v_yaw).substr(0, std::to_string(v_yaw).find(".")+3), cv::Point(50, 50), cv::FONT_HERSHEY_DUPLEX, 1.0, CV_RGB(0, 0, 255), 2);
    cv::putText(image, "pitch: "+std::to_string(v_pitch).substr(0, std::to_string(v_pitch).find(".")+3), cv::Point(50, 80), cv::FONT_HERSHEY_DUPLEX, 1.0, CV_RGB(0, 255, 0), 2);
    cv::putText(image, "roll: "+std::to_string(v_roll).substr(0, std::to_string(v_roll).find(".")+3), cv::Point(50, 110), cv::FONT_HERSHEY_DUPLEX, 1.0, CV_RGB(255, 0, 0), 2);
    //
    std::cout << "yaw: " << v_yaw << std::endl;
    std::cout << "pitch: " << v_pitch << std::endl;
    std::cout << "roll: " << v_roll << std::endl;
    // cv::imwrite("../images/pose.jpg", image);
    std::cout << faces[0].location_ << std::endl;
    cv::Mat output;
    draw(image, faces, output);

    cv::imwrite(output_path, output);
    return 0;
}