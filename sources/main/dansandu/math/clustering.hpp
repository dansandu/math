#pragma once

#include "dansandu/math/library_export.hpp"
#include "dansandu/math/matrix.hpp"

#include <vector>

namespace dansandu::math::clustering
{

DANSANDU_MATH_EXPORT std::vector<int> kMeans(const dansandu::math::matrix::ConstantMatrixView<float> samples,
                                             const dansandu::math::matrix::MatrixView<float> centroids,
                                             const int iterations);

DANSANDU_MATH_EXPORT std::vector<int> kMeans(const dansandu::math::matrix::ConstantMatrixView<double> samples,
                                             const dansandu::math::matrix::MatrixView<double> centroids,
                                             const int iterations);

}
