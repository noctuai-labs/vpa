#pragma once
#include "nct_sec/blob_scrambler.hpp"

namespace nct::sec {

BlobScrambler::Order SCRAMBLE_ORDER =
    {34, 26, 46, 8, 63, 22, 48, 0, 10, 53, 13, 40, 7, 31, 38, 37, 45, 50, 24, 4, 29, 28, 56, 25, 11, 16, 41, 52,
     43, 60, 33, 27, 49, 32, 1, 19, 42, 54, 44, 6, 36, 57, 18, 61, 55, 5, 23, 14, 58, 12, 51, 17, 9, 20, 2, 3, 30,
     39, 47, 59, 21, 35, 62, 15};

int N_ITERS = 10000;

}