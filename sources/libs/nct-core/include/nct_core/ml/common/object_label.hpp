#pragma once

#include <nct_core/exceptions.hpp>
#include <nct_core/serialization.hpp>
#include <cassert>
#include <fmt/format.h>

#ifndef LABEL_STRING_MAP
#define LABEL_STRING_MAP                                                                                              \
  {                                                                                                                   \
    {nct::ml::ObjectLabel::PERSON, "PERSON"}, {nct::ml::ObjectLabel::BICYCLE, "BICYCLE"},                             \
        {nct::ml::ObjectLabel::CAR, "CAR"}, {nct::ml::ObjectLabel::MOTORCYCLE, "MOTORCYCLE"},                         \
        {nct::ml::ObjectLabel::AIRPLANE, "AIRPLANE"}, {nct::ml::ObjectLabel::BUS, "BUS"},                             \
        {nct::ml::ObjectLabel::TRAIN, "TRAIN"}, {nct::ml::ObjectLabel::TRUCK, "TRUCK"},                               \
        {nct::ml::ObjectLabel::BOAT, "BOAT"}, {nct::ml::ObjectLabel::TRAFFIC_LIGHT, "TRAFFIC_LIGHT"},                 \
        {nct::ml::ObjectLabel::FIRE_HYDRANT, "FIRE_HYDRANT"}, {nct::ml::ObjectLabel::STOP_SIGN, "STOP_SIGN"},         \
        {nct::ml::ObjectLabel::PARKING_METER, "PARKING_METER"}, {nct::ml::ObjectLabel::BENCH, "BENCH"},               \
        {nct::ml::ObjectLabel::BIRD, "BIRD"}, {nct::ml::ObjectLabel::CAT, "CAT"}, {nct::ml::ObjectLabel::DOG, "DOG"}, \
        {nct::ml::ObjectLabel::HORSE, "HORSE"}, {nct::ml::ObjectLabel::SHEEP, "SHEEP"},                               \
        {nct::ml::ObjectLabel::COW, "COW"}, {nct::ml::ObjectLabel::ELEPHANT, "ELEPHANT"},                             \
        {nct::ml::ObjectLabel::BEAR, "BEAR"}, {nct::ml::ObjectLabel::ZEBRA, "ZEBRA"},                                 \
        {nct::ml::ObjectLabel::GIRAFFE, "GIRAFFE"}, {nct::ml::ObjectLabel::BACKPACK, "BACKPACK"},                     \
        {nct::ml::ObjectLabel::UMBRELLA, "UMBRELLA"}, {nct::ml::ObjectLabel::HANDBAG, "HANDBAG"},                     \
        {nct::ml::ObjectLabel::TIE, "TIE"}, {nct::ml::ObjectLabel::SUITCASE, "SUITCASE"},                             \
        {nct::ml::ObjectLabel::FRISBEE, "FRISBEE"}, {nct::ml::ObjectLabel::SKIS, "SKIS"},                             \
        {nct::ml::ObjectLabel::SNOWBOARD, "SNOWBOARD"}, {nct::ml::ObjectLabel::SPORTS_BALL, "SPORTS_BALL"},           \
        {nct::ml::ObjectLabel::KITE, "KITE"}, {nct::ml::ObjectLabel::BASEBALL_BAT, "BASEBALL_BAT"},                   \
        {nct::ml::ObjectLabel::BASEBALL_GLOVE, "BASEBALL_GLOVE"}, {nct::ml::ObjectLabel::SKATEBOARD, "SKATEBOARD"},   \
        {nct::ml::ObjectLabel::SURFBOARD, "SURFBOARD"}, {nct::ml::ObjectLabel::TENNIS_RACKET, "TENNIS_RACKET"},       \
        {nct::ml::ObjectLabel::BOTTLE, "BOTTLE"}, {nct::ml::ObjectLabel::WINE_GLASS, "WINE_GLASS"},                   \
        {nct::ml::ObjectLabel::CUP, "CUP"}, {nct::ml::ObjectLabel::FORK, "FORK"},                                     \
        {nct::ml::ObjectLabel::KNIFE, "KNIFE"}, {nct::ml::ObjectLabel::SPOON, "SPOON"},                               \
        {nct::ml::ObjectLabel::BOWL, "BOWL"}, {nct::ml::ObjectLabel::BANANA, "BANANA"},                               \
        {nct::ml::ObjectLabel::APPLE, "APPLE"}, {nct::ml::ObjectLabel::SANDWICH, "SANDWICH"},                         \
        {nct::ml::ObjectLabel::ORANGE, "ORANGE"}, {nct::ml::ObjectLabel::BROCCOLI, "BROCCOLI"},                       \
        {nct::ml::ObjectLabel::CARROT, "CARROT"}, {nct::ml::ObjectLabel::HOT_DOG, "HOT_DOG"},                         \
        {nct::ml::ObjectLabel::PIZZA, "PIZZA"}, {nct::ml::ObjectLabel::DONUT, "DONUT"},                               \
        {nct::ml::ObjectLabel::CAKE, "CAKE"}, {nct::ml::ObjectLabel::CHAIR, "CHAIR"},                                 \
        {nct::ml::ObjectLabel::COUCH, "COUCH"}, {nct::ml::ObjectLabel::POTTED_PLANT, "POTTED_PLANT"},                 \
        {nct::ml::ObjectLabel::BED, "BED"}, {nct::ml::ObjectLabel::DINING_TABLE, "DINING_TABLE"},                     \
        {nct::ml::ObjectLabel::TOILET, "TOILET"}, {nct::ml::ObjectLabel::TV, "TV"},                                   \
        {nct::ml::ObjectLabel::LAPTOP, "LAPTOP"}, {nct::ml::ObjectLabel::MOUSE, "MOUSE"},                             \
        {nct::ml::ObjectLabel::REMOTE, "REMOTE"}, {nct::ml::ObjectLabel::KEYBOARD, "KEYBOARD"},                       \
        {nct::ml::ObjectLabel::CELL_PHONE, "CELL_PHONE"}, {nct::ml::ObjectLabel::MICROWAVE, "MICROWAVE"},             \
        {nct::ml::ObjectLabel::OVEN, "OVEN"}, {nct::ml::ObjectLabel::TOASTER, "TOASTER"},                             \
        {nct::ml::ObjectLabel::SINK, "SINK"}, {nct::ml::ObjectLabel::REFRIGERATOR, "REFRIGERATOR"},                   \
        {nct::ml::ObjectLabel::BOOK, "BOOK"}, {nct::ml::ObjectLabel::CLOCK, "CLOCK"},                                 \
        {nct::ml::ObjectLabel::VASE, "VASE"}, {nct::ml::ObjectLabel::SCISSORS, "SCISSORS"},                           \
        {nct::ml::ObjectLabel::TEDDY_BEAR, "TEDDY_BEAR"}, {nct::ml::ObjectLabel::HAIR_DRIER, "HAIR_DRIER"},           \
        {nct::ml::ObjectLabel::TOOTHBRUSH, "TOOTHBRUSH"}, {nct::ml::ObjectLabel::HUMAN_HEAD, "HUMAN_HEAD"},           \
        {nct::ml::ObjectLabel::FLARE_FIRE, "FLARE_FIRE"}, {                                                           \
      nct::ml::ObjectLabel::FLARE_SMOKE, "FLARE_SMOKE"                                                                \
    }                                                                                                                 \
  }
#endif

namespace nct::ml {

enum class ObjectLabel {
  PERSON,
  BICYCLE,
  CAR,
  MOTORCYCLE,
  AIRPLANE,
  BUS,
  TRAIN,
  TRUCK,
  BOAT,
  TRAFFIC_LIGHT,
  FIRE_HYDRANT,
  STOP_SIGN,
  PARKING_METER,
  BENCH,
  BIRD,
  CAT,
  DOG,
  HORSE,
  SHEEP,
  COW,
  ELEPHANT,
  BEAR,
  ZEBRA,
  GIRAFFE,
  BACKPACK,
  UMBRELLA,
  HANDBAG,
  TIE,
  SUITCASE,
  FRISBEE,
  SKIS,
  SNOWBOARD,
  SPORTS_BALL,
  KITE,
  BASEBALL_BAT,
  BASEBALL_GLOVE,
  SKATEBOARD,
  SURFBOARD,
  TENNIS_RACKET,
  BOTTLE,
  WINE_GLASS,
  CUP,
  FORK,
  KNIFE,
  SPOON,
  BOWL,
  BANANA,
  APPLE,
  SANDWICH,
  ORANGE,
  BROCCOLI,
  CARROT,
  HOT_DOG,
  PIZZA,
  DONUT,
  CAKE,
  CHAIR,
  COUCH,
  POTTED_PLANT,
  BED,
  DINING_TABLE,
  TOILET,
  TV,
  LAPTOP,
  MOUSE,
  REMOTE,
  KEYBOARD,
  CELL_PHONE,
  MICROWAVE,
  OVEN,
  TOASTER,
  SINK,
  REFRIGERATOR,
  BOOK,
  CLOCK,
  VASE,
  SCISSORS,
  TEDDY_BEAR,
  HAIR_DRIER,
  TOOTHBRUSH,
  HUMAN_HEAD,
  FLARE_FIRE,
  FLARE_SMOKE,
  SIZE
};

class ObjectLabelSerializer : public Serializer<ObjectLabel> {
 public:
  nlohmann::json to_json(const ObjectLabel &item) const override;
  ObjectLabel from_json(const nlohmann::json &json_object) const override;
};

}

namespace fmt {
template <>
struct formatter<nct::ml::ObjectLabel> {
  template <typename ParseContext>
  constexpr auto parse(ParseContext &ctx) {
    return ctx.begin();
  }

  template <typename FormatContext>
  auto format(nct::ml::ObjectLabel const &label, FormatContext &ctx) {
    const std::map<nct::ml::ObjectLabel, std::string_view> label_string_map = LABEL_STRING_MAP;
    if (label_string_map.size() != static_cast<int>(nct::ml::ObjectLabel::SIZE)) {
      const std::string message{"Object labels formatting is not implemented for all labels."};
      throw nct::NoctuaiError(message);
    }
    return format_to(ctx.out(), "{}", label_string_map.at(label));
  }
};

}