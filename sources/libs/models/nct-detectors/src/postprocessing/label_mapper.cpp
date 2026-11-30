#include "nct_detectors/postprocessing/label_mapper.hpp"

#include <fmt/format.h>

namespace nct::ml {

template <typename K1, typename K2>
boost::bimap<K1, K2> create_bimap(std::initializer_list<typename boost::bimap<K1, K2>::value_type> entities) {
  return boost::bimap<K1, K2>(entities.begin(), entities.end());
}

boost::bimap<int, ObjectLabel> static COCOMapping = create_bimap<int, ObjectLabel>(
    {{0, ObjectLabel::PERSON},         {1, ObjectLabel::BICYCLE},       {2, ObjectLabel::CAR},
     {3, ObjectLabel::MOTORCYCLE},     {4, ObjectLabel::AIRPLANE},      {5, ObjectLabel::BUS},
     {6, ObjectLabel::TRAIN},          {7, ObjectLabel::TRUCK},         {8, ObjectLabel::BOAT},
     {9, ObjectLabel::TRAFFIC_LIGHT},  {10, ObjectLabel::FIRE_HYDRANT}, {11, ObjectLabel::STOP_SIGN},
     {12, ObjectLabel::PARKING_METER}, {13, ObjectLabel::BENCH},        {14, ObjectLabel::BIRD},
     {15, ObjectLabel::CAT},           {16, ObjectLabel::DOG},          {17, ObjectLabel::HORSE},
     {18, ObjectLabel::SHEEP},         {19, ObjectLabel::COW},          {20, ObjectLabel::ELEPHANT},
     {21, ObjectLabel::BEAR},          {22, ObjectLabel::ZEBRA},        {23, ObjectLabel::GIRAFFE},
     {24, ObjectLabel::BACKPACK},      {25, ObjectLabel::UMBRELLA},     {26, ObjectLabel::HANDBAG},
     {27, ObjectLabel::TIE},           {28, ObjectLabel::SUITCASE},     {29, ObjectLabel::FRISBEE},
     {30, ObjectLabel::SKIS},          {31, ObjectLabel::SNOWBOARD},    {32, ObjectLabel::SPORTS_BALL},
     {33, ObjectLabel::KITE},          {34, ObjectLabel::BASEBALL_BAT}, {35, ObjectLabel::BASEBALL_GLOVE},
     {36, ObjectLabel::SKATEBOARD},    {37, ObjectLabel::SURFBOARD},    {38, ObjectLabel::TENNIS_RACKET},
     {39, ObjectLabel::BOTTLE},        {40, ObjectLabel::WINE_GLASS},   {41, ObjectLabel::CUP},
     {42, ObjectLabel::FORK},          {43, ObjectLabel::KNIFE},        {44, ObjectLabel::SPOON},
     {45, ObjectLabel::BOWL},          {46, ObjectLabel::BANANA},       {47, ObjectLabel::APPLE},
     {48, ObjectLabel::SANDWICH},      {49, ObjectLabel::ORANGE},       {50, ObjectLabel::BROCCOLI},
     {51, ObjectLabel::CARROT},        {52, ObjectLabel::HOT_DOG},      {53, ObjectLabel::PIZZA},
     {54, ObjectLabel::DONUT},         {55, ObjectLabel::CAKE},         {56, ObjectLabel::CHAIR},
     {57, ObjectLabel::COUCH},         {58, ObjectLabel::POTTED_PLANT}, {59, ObjectLabel::BED},
     {60, ObjectLabel::DINING_TABLE},  {61, ObjectLabel::TOILET},       {62, ObjectLabel::TV},
     {63, ObjectLabel::LAPTOP},        {64, ObjectLabel::MOUSE},        {65, ObjectLabel::REMOTE},
     {66, ObjectLabel::KEYBOARD},      {67, ObjectLabel::CELL_PHONE},   {68, ObjectLabel::MICROWAVE},
     {69, ObjectLabel::OVEN},          {70, ObjectLabel::TOASTER},      {71, ObjectLabel::SINK},
     {72, ObjectLabel::REFRIGERATOR},  {73, ObjectLabel::BOOK},         {74, ObjectLabel::CLOCK},
     {75, ObjectLabel::VASE},          {76, ObjectLabel::SCISSORS},     {77, ObjectLabel::TEDDY_BEAR},
     {78, ObjectLabel::HAIR_DRIER},    {79, ObjectLabel::TOOTHBRUSH}});

boost::bimap<int, ObjectLabel> static BedExitMapping = create_bimap<int, ObjectLabel>({{0, ObjectLabel::PERSON},
                                                                                       {1, ObjectLabel::BED},
                                                                                       {2, ObjectLabel::CHAIR},
                                                                                       {3, ObjectLabel::COUCH},
                                                                                       {4, ObjectLabel::POTTED_PLANT},
                                                                                       {5, ObjectLabel::HUMAN_HEAD}});

boost::bimap<int, ObjectLabel> static FlareInspectionMapping =
    create_bimap<int, ObjectLabel>({{0, ObjectLabel::FLARE_SMOKE}, {1, ObjectLabel::FLARE_FIRE}});

ObjectLabel LabelMapper::get_object_class(int class_id) const {
  auto it = class_id_mapping_.left.find(class_id);
  if (it == class_id_mapping_.left.end()) {
    throw InvalidObjectLabel(fmt::format("Class label: {} is invalid in COCO labels", class_id));
  }

  return it->second;
}

int LabelMapper::get_class_id(ObjectLabel object_class) const {
  auto it = class_id_mapping_.right.find(object_class);
  if (it == class_id_mapping_.right.end()) {
    throw InvalidObjectLabel(fmt::format("Mapping for class label: {} is not defined", static_cast<int>(object_class)));
  }

  return it->second;
}

LabelMapper::LabelMapper(const boost::bimap<int, ObjectLabel> &class_id_mapping)
    : class_id_mapping_(class_id_mapping) {}

std::unique_ptr<LabelMapper> LabelMapper::create(LabelMapperVariant variant) {
  switch (variant) {
    case LabelMapperVariant::COCO80:
      return std::make_unique<LabelMapper>(COCOMapping);
    case LabelMapperVariant::BedExit5:
      return std::make_unique<LabelMapper>(BedExitMapping);
    case LabelMapperVariant::FlareInspection:
      return std::make_unique<LabelMapper>(FlareInspectionMapping);
  }
  throw InvalidArgument("Invalid label mapping type");
}

}