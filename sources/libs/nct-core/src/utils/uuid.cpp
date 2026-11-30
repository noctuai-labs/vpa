#include "nct_core/utils/uuid.hpp"

#include <boost/uuid/uuid_generators.hpp>
#include <boost/uuid/uuid_io.hpp>

namespace nct {

UUID generate_uuid() {
  using namespace boost::uuids;
  static random_generator generator = random_generator();

  return boost::uuids::to_string(generator());
}

}