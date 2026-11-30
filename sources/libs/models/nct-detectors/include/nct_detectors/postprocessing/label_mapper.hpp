#pragma once

#include <boost/bimap.hpp>
#include <map>
#include <nct_core/exceptions.hpp>
#include <nct_core/ml/common/object_label.hpp>
#include <vector>

namespace nct::ml {

enum class LabelMapperVariant { COCO80, BedExit5, FlareInspection };

class LabelMapper {
 public:
  explicit LabelMapper(const boost::bimap<int, ObjectLabel>& class_id_mapping);

  [[nodiscard]] ObjectLabel get_object_class(int class_id) const;
  [[nodiscard]] int get_class_id(ObjectLabel object_class) const;

  [[nodiscard]] static std::unique_ptr<LabelMapper> create(LabelMapperVariant variant);

 private:
  boost::bimap<int, ObjectLabel> class_id_mapping_;
};

class InvalidObjectLabel : public NoctuaiError {
  using NoctuaiError::NoctuaiError;
};

}