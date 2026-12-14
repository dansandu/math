#pragma once

#include "dansandu/math/library_export.hpp"

#include <vector>

namespace dansandu::math::permutation
{

DANSANDU_MATH_EXPORT std::vector<int> getIdentityPermutation(const int n);

DANSANDU_MATH_EXPORT std::vector<int> getInvertedPermutation(const std::vector<int>& permutation);

}
