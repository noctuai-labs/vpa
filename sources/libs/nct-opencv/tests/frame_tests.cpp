#include <gtest/gtest.h>
#include "nct_opencv/frames/frames.hpp"
#include "nct_opencv/frames/transformers/extractor.hpp"
#include "nct_opencv/frames/transformers/mosaicer.hpp"

static bool is_uniform_color(const cv::cuda::GpuMat &image, unsigned char desired_color) {
  cv::Mat cpu_mat;
  image.download(cpu_mat);
  const auto color_count = std::count(cpu_mat.begin<unsigned char>(), cpu_mat.end<unsigned char>(), desired_color);
  return color_count == image.rows * image.cols;
}

static bool is_uniform_color(const cv::cuda::GpuMat &image, cv::Scalar desired_color) {
  cv::Mat cpu_mat;
  image.download(cpu_mat);
  for (auto row = 0; row < cpu_mat.rows; row++) {
    for (auto col = 0; col < cpu_mat.cols; col++) {
      const auto &curr_elem = cpu_mat.at<cv::Vec3b>(row, col);
      if (curr_elem[0] != desired_color[0] ||
          curr_elem[1] != desired_color[1] ||
          curr_elem[2] != desired_color[2])
        return false;
    }
  }
  return true;
}

TEST(OpenCVTransformersTest, CanAddFrameToBatch) {
  cv::cuda::GpuMat source_image(10, 10, CV_8UC3, cv::Scalar_<unsigned char>(0));
  nct::frames::opencv::Frame input_frame{source_image,"test_1"};
  nct::frames::opencv::BatchedFrames batch;
  batch.add_frame(input_frame);
  const auto &buffer_descriptors = batch.get_buffer_descriptions();
  const auto frame_count = batch.get_frame_count();

  //Check correctness of the addition
  ASSERT_TRUE(frame_count == 1);
  ASSERT_TRUE(buffer_descriptors.size() == 1);
  ASSERT_TRUE(buffer_descriptors[0].resolution.width == 10 && buffer_descriptors[0].resolution.height == 10);
  //Check whether the content have been actually copied - IT SHOULD!
  const auto &batch_frame = dynamic_cast<const nct::frames::opencv::Frame &>(batch[0]);
  const auto &batch_image = batch_frame.get_frame_data();

  //Check if the mats are sharing memory
  ASSERT_TRUE(source_image.data == batch_image.data);
}

TEST(OpenCVTransformersTest, CanCorrectlyExtractFromFrame) {
  std::vector<nct::AbsoluteBox> cut_boxes;
  cut_boxes.push_back(nct::AbsoluteBox(0, 0, 4, 4));
  cut_boxes.push_back(nct::AbsoluteBox(5, 5, 10, 10));
  cut_boxes.push_back(nct::AbsoluteBox(5, 0, 10, 5));
  cut_boxes.push_back(nct::AbsoluteBox(0, 5, 5, 10));

  cv::Mat source_image(10, 10, CV_8UC3, cv::Scalar_<unsigned char>(0));
  source_image(cv::Rect_<unsigned char>(5, 5, 5, 5)).setTo(cv::Scalar(0, 0, 255)); //Blue bottom right
  source_image(cv::Rect_<unsigned char>(5, 0, 5, 5)).setTo(cv::Scalar(255, 0, 0)); //Red top right
  source_image(cv::Rect_<unsigned char>(0, 5, 5, 5)).setTo(cv::Scalar(0, 255, 0)); //Green bottom left
  cv::cuda::GpuMat source_gpu;
  source_gpu.upload(source_image);
  nct::frames::opencv::Frame assembled_frame(source_gpu,"test_1");

  nct::frames::opencv::Extractor extractor;
  const auto &disassembled_batch = extractor.extract_regions(assembled_frame, cut_boxes);

  ASSERT_TRUE(disassembled_batch->get_frame_count() == 4);

  const auto &tl_frame = (*disassembled_batch)[0];
  const auto &tl_cv_mat = dynamic_cast<const nct::frames::opencv::Frame &>(tl_frame).get_frame_data();
  ASSERT_TRUE(is_uniform_color(tl_cv_mat, cv::Scalar(0, 0, 0)));

  const auto &br_frame = (*disassembled_batch)[1];
  const auto &br_cv_mat = dynamic_cast<const nct::frames::opencv::Frame &>(br_frame).get_frame_data();
  ASSERT_TRUE(is_uniform_color(br_cv_mat, cv::Scalar(0, 0, 255)));

  const auto &tr_frame = (*disassembled_batch)[2];
  const auto &tr_cv_mat = dynamic_cast<const nct::frames::opencv::Frame &>(tr_frame).get_frame_data();
  ASSERT_TRUE(is_uniform_color(tr_cv_mat, cv::Scalar(255, 0, 0)));

  const auto &bl_frame = (*disassembled_batch)[3];
  const auto &bl_cv_mat = dynamic_cast<const nct::frames::opencv::Frame &>(bl_frame).get_frame_data();
  ASSERT_TRUE(is_uniform_color(bl_cv_mat, cv::Scalar(0, 255, 0)));
}

TEST(OpenCVTransformersTest, CanExtractFromBatch) {
//  given:
  using cv::cuda::GpuMat;
  using nct::AbsoluteBox;
  using nct::Resolution;
  using nct::frames::AFrame;
  using nct::frames::opencv::Frame;
  using nct::frames::opencv::BatchedFrames;
  using nct::frames::BoxesToExtract;

  GpuMat red_mat(5, 5, CV_8UC3, cv::Scalar(255, 0, 0));
  GpuMat blue_mat(5, 5, CV_8UC3, cv::Scalar(0, 0, 255));

  auto source_batch = BatchedFrames({
                                        Frame(red_mat, "red_frame"), Frame(blue_mat, "blue_frame")
                                    });

  auto regions_to_extract = std::vector<BoxesToExtract>{
      {AbsoluteBox(0, 0, 2, 2), AbsoluteBox(2, 2, 3, 3)},
      {AbsoluteBox(0, 0, 1, 1), AbsoluteBox(3, 3, 4, 4), AbsoluteBox(2, 2, 3, 3)}
  };
  auto extractor = nct::frames::opencv::Extractor();

//  when:
  auto extracted_frames = extractor.extract_regions(source_batch, regions_to_extract);

//  then:
  auto check_extracted_frame =
      [](const AFrame &frame, const cv::Scalar &expected_color, const nct::Resolution &expected_resolution) {
        auto ocv_frame = dynamic_cast<const Frame &>(frame);

        EXPECT_TRUE(is_uniform_color(ocv_frame.get_frame_data(), expected_color));
        EXPECT_EQ(ocv_frame.get_resolution(), expected_resolution);
      };

  EXPECT_EQ(extracted_frames->get_frame_count(), 5);
  check_extracted_frame((*extracted_frames)[0], cv::Scalar(255, 0, 0), Resolution(2, 2));
  check_extracted_frame((*extracted_frames)[1], cv::Scalar(255, 0, 0), Resolution(1, 1));
  check_extracted_frame((*extracted_frames)[2], cv::Scalar(0, 0, 255), Resolution(1, 1));
  check_extracted_frame((*extracted_frames)[3], cv::Scalar(0, 0, 255), Resolution(1, 1));
  check_extracted_frame((*extracted_frames)[4], cv::Scalar(0, 0, 255), Resolution(1, 1));
}

TEST(OpenCVTransformersTest, ExtractFromBatchReportsFailure) {
//  given:

  auto source_batch = nct::frames::opencv::BatchedFrames(3,
                                                             nct::Resolution(10, 10),
                                                             nct::frames::buffer::PixelType::UINT8_RGB);
  auto extractor = nct::frames::opencv::Extractor();

  //  then
  EXPECT_THROW(auto result_batch = extractor.extract_regions(source_batch, {}), nct::InvalidArgument);
  EXPECT_THROW(auto result_batch = extractor.extract_regions(source_batch, {{}, {}, {}, {}}), nct::InvalidArgument);
}

//TEST(OpenCVTransformersTest, CanMosaicToSingleFrame){
//
//  using namespace nct::frames::opencv;
//
//  cv::cuda::GpuMat red_mat(20, 20, CV_8UC3, cv::Scalar(255, 0, 0));
//  cv::cuda::GpuMat blue_mat(20, 20, CV_8UC3, cv::Scalar(0, 0, 255));
//  cv::cuda::GpuMat white_mat(20, 20, CV_8UC3, cv::Scalar(255, 255, 255));
//  cv::cuda::GpuMat green_mat(20,20,CV_8UC3, cv::Scalar(0,255,0));
//  cv::cuda::GpuMat target_mosaic_mat(20,20,CV_8UC3, cv::Scalar(0,0,0));
//
//  BatchedFrames source_batch({
//                                        Frame(white_mat), Frame(red_mat),
//                                        Frame(blue_mat), Frame(green_mat)
//                                    });
//
//  BatchedFrames target_batch({
//    Frame(target_mosaic_mat)
//  });
//
//  std::vector<uint32_t> object_id_list;
//  object_id_list.push_back(0); // White
//  object_id_list.push_back(1); // Red
//  object_id_list.push_back(2); // Blue
//  object_id_list.push_back(3); // Green
//
//  nct::frames::transformers::Mosaicer mosaicer(1);
//  auto result_info = mosaicer.mosaic_frames(source_batch,target_batch, object_id_list,nct::Resolution(20,20),nct::Resolution(2,2));
//
//  const auto& result_cv_frame = dynamic_cast<const nct::frames::opencv::Frame&>(target_batch[0]); //There should be precisely one
//  const auto& white_res_mat = result_cv_frame.get_frame_data()(cv::Rect_<int>(0, 0, 10, 10));
//  const auto& red_res_mat = result_cv_frame.get_frame_data()(cv::Rect_<int>(10, 0, 10, 10));
//  //Check data correctness
//  EXPECT_TRUE(is_uniform_color(white_res_mat,cv::Scalar(255,255,255)));
//  EXPECT_TRUE(is_uniform_color(red_res_mat,cv::Scalar(255,0,0)));
//
//  //Check placement correctness
//  auto white_oject_id = result_info->get_object_id_for_point(0, nct::Point<int>(5,5));
//  auto red_object_id = result_info->get_object_id_for_point(0, nct::Point<int>(15,5));
//  EXPECT_TRUE(white_oject_id == 0);
//  EXPECT_TRUE(red_object_id == 1);
//
//  //Check scale back correctness
//  EXPECT_THROW(result_info->translate_to_original_coordinate_space(0,nct::Point<int>(15,15)), nct::NoctuaiError);
//  auto translated_point = result_info->translate_to_original_coordinate_space(0,nct::Point<int>(5,5));
//  EXPECT_TRUE(translated_point.x == 10 && translated_point.y == 10);
//
//}
//
//TEST(OpenCVTransformersTest, CanCorrectlyPlaceMosaics){
//  using namespace nct::frames::opencv;
//  cv::cuda::GpuMat white_mat(10, 20, CV_8UC3, cv::Scalar(255, 255, 255));
//  cv::cuda::GpuMat green_mat(20,10,CV_8UC3, cv::Scalar(0,255,0));
//  cv::cuda::GpuMat target_mosaic_mat(20,20,CV_8UC3, cv::Scalar(0,0,0));
//
//  BatchedFrames source_batch({
//                                 Frame(white_mat), Frame(green_mat)
//                             });
//
//  BatchedFrames target_batch({
//                                 Frame(target_mosaic_mat)
//                             });
//
//  std::vector<uint32_t> object_id_list;
//  object_id_list.push_back(0); // White
//  object_id_list.push_back(1); // green
//
//  nct::frames::transformers::Mosaicer mosaicer(1);
//  auto result_info = mosaicer.mosaic_frames(source_batch,target_batch, object_id_list,nct::Resolution(20,20),nct::Resolution(2,2));
//  const auto& result_cv_frame = dynamic_cast<const nct::frames::opencv::Frame&>(target_batch[0]); //There should be precisely one
//
//  const auto& white_cell = result_info->get_cell_for_object(0);
//  const auto& white_res_mat = result_cv_frame.get_frame_data()(cv::Rect_<int>(white_cell.scaled_image_bounds.top_left.x, white_cell.scaled_image_bounds.top_left.y,
//                                                                              white_cell.scaled_image_bounds.width, white_cell.scaled_image_bounds.height));
//  const auto& green_cell = result_info->get_cell_for_object(1);
//  const auto& green_res_mat = result_cv_frame.get_frame_data()(cv::Rect_<int>(green_cell.scaled_image_bounds.top_left.x, green_cell.scaled_image_bounds.top_left.y,
//                                                                              green_cell.scaled_image_bounds.width, green_cell.scaled_image_bounds.height));
//
//  EXPECT_TRUE(is_uniform_color(white_res_mat,cv::Scalar(255,255,255)));
//  EXPECT_TRUE(is_uniform_color(green_res_mat,cv::Scalar(0,255,0)));
//}