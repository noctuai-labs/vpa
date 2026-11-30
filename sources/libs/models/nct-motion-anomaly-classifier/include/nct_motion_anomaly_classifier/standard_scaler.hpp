//
// Created by mkuprowski on 07.09.22.
//
#include "data_structs.hpp"

namespace nct::ml::motion_anomaly{
class StandardScaler{
 public:
    StandardScaler() = default;

    void scale_observation(Observation& observation_to_scale);
};
}