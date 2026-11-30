#include "nct_core/ml/common/object_label.hpp"

#include <map>
#include <string_view>

namespace nct::ml {
NLOHMANN_JSON_SERIALIZE_ENUM(ObjectLabel, LABEL_STRING_MAP)

nlohmann::json ObjectLabelSerializer::to_json(const ObjectLabel &item) const { return item; }

ObjectLabel ObjectLabelSerializer::from_json(const nlohmann::json &json_object) const {
  return json_object.get<ObjectLabel>();
}
}