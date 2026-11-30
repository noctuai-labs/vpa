#pragma once
#include <nct_core/geometry/primitives.hpp>

namespace nct {

const Polygon first_zone =
    Polygon({RelativePoint(0.f, 0.f), RelativePoint(0.5f, 0.f), RelativePoint(0.5f, 0.5f), RelativePoint(0.0f, 0.5f)});

const Polygon second_zone =
    Polygon({RelativePoint(0.5f, 0.f), RelativePoint(1.f, 0.f), RelativePoint(1.f, 0.5f), RelativePoint(0.5f, 0.5f)});

}