#include <iostream>
#include <string>

#include <opencv2/opencv.hpp>
#include <apriltag/apriltag.h>
#include <apriltag/tag36h11.h>

int main(int argc, char** argv)
{
  std::string input_image_path(argv[1]);

  cv::Mat image = cv::imread(input_image_path);

  if (image.empty())
  {
    std::cerr << "Could not open or find the image" << std::endl;
    return -1;
  }

  cv::Mat gray_image;
  cv::cvtColor(image, gray_image, cv::COLOR_BGR2GRAY);

  apriltag_family_t* family = tag36h11_create();
  apriltag_detector_t* detector = apriltag_detector_create();
  apriltag_detector_add_family(detector, family);

  detector->quad_decimate = 1.0;
  detector->quad_sigma = 0.0;
  detector->nthreads = 4;

  image_u8_t image_header = {
    .width = gray_image.cols,
    .height = gray_image.rows,
    .stride = gray_image.cols,
    .buf = gray_image.data
  };

  zarray_t *detections = apriltag_detector_detect(detector, &image_header);

  for (int i = 0; i < zarray_size(detections); i++)
  {
    apriltag_detection_t *det;
    zarray_get(detections, i, &det);

    std::cout << "tag ID: " << det->id << std::endl;

    cv::Point2f corners[4];
    for (int j = 0; j < 4; j++)
    {
      corners[j] = cv::Point2f(det->p[j][0], det->p[j][1]);
    }

    for (int j = 0; j < 4; j++)
    {
      cv::line(image, corners[j], corners[(j + 1) % 4], cv::Scalar(0, 255, 0), 2);
    }

    cv::Point2f center(det->c[0], det->c[1]);
    cv::putText(image, std::to_string(det->id), center, cv::FONT_HERSHEY_SIMPLEX, 1, cv::Scalar(0, 0, 255), 2);
  }

  cv::imwrite("result.png", image);

  apriltag_detections_destroy(detections);
  apriltag_detector_destroy(detector);
  tag36h11_destroy(family);

  return 0;
}
