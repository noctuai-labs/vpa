#pragma once
#include "object_label.hpp"
#include "nct_core/geometry/primitives.hpp"

#include <magic_enum.hpp>

namespace nct::ml {

using ObjectID = uint64_t;
constexpr uint64_t UNTRACKED_ID = 0xFFFFFFFFFFFFFFFF;

struct DetectedObject {
  uint64_t id;
  ObjectLabel label;
  float confidence;
  AbsoluteBox absolute_box;
  RelativeBox relative_box;

  DetectedObject(ObjectLabel label_, float confidence_, const AbsoluteBox &absolute_box_,
                 const RelativeBox &relative_box_)
      : id(UNTRACKED_ID),
        label(label_),
        confidence(confidence_),
        absolute_box(absolute_box_),
        relative_box(relative_box_) {}

  DetectedObject(uint64_t id_, ObjectLabel label_, float confidence_, const AbsoluteBox &absolute_box_,
                 const RelativeBox &relative_box_)
      : id(id_), label(label_), confidence(confidence_), absolute_box(absolute_box_), relative_box(relative_box_) {}

  bool operator==(const DetectedObject &rhs) const {
    return std::tie(id, label, confidence, absolute_box, relative_box) ==
           std::tie(rhs.id, rhs.label, rhs.confidence, rhs.absolute_box, rhs.relative_box);
  }

  bool operator!=(const DetectedObject &rhs) const { return !(rhs == *this); }

  friend std::ostream &operator<<(std::ostream &os, const DetectedObject &object) {
    os << "label: " << magic_enum::enum_name(object.label) << " confidence: " << object.confidence
       << " absolute bbox: {" << object.absolute_box << "} relative bbox: {" << object.relative_box << "}";
    return os;
  }
};

using DetectedObjects = std::vector<DetectedObject>;

class DetectedObjectSerializer : public Serializer<DetectedObject> {
 public:
  DetectedObject from_json(const nlohmann::json &json) const override;
  nlohmann::json to_json(const DetectedObject &object) const override;

 private:
  AbsoluteBoxSerializer absolute_box_serializer_;
  RelativeBoxSerializer relative_box_serializer_;
  ObjectLabelSerializer object_label_serializer_;
};

}