#pragma once

namespace nct::ml::firesmoke::efficientnetB1 {
static constexpr int INPUT_WIDTH = 240;
static constexpr int INPUT_HEIGHT = 240;
static constexpr int INPUT_CHANNELS = 3;

static constexpr int MAX_BATCH_SIZE = 4;
static constexpr int MIN_BATCH_SIZE = 1;
static constexpr int OPT_BATCH_SIZE = 4;
}