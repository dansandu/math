#include "dansandu/math/permutation.hpp"
#include "dansandu/radiance/radiance.hpp"

#include <stdexcept>
#include <vector>

using dansandu::math::permutation::getIdentityPermutation;
using dansandu::math::permutation::getInvertedPermutation;

TEST_CLASS(PermutationTest)
{
public:
    TEST_METHOD(identity_permutation)
    {
        REQUIRE(getIdentityPermutation(5) == std::vector<int>{{0, 1, 2, 3, 4}});
    }

    TEST_METHOD(empty_identity_permutation)
    {
        REQUIRE(getIdentityPermutation(0) == std::vector<int>{});
    }

    TEST_METHOD(identity_permutation_with_negative_size_throws)
    {
        REQUIRE_THROW(std::logic_error, getIdentityPermutation(-2));
    }

    TEST_METHOD(inverted_permutation)
    {
        REQUIRE(getInvertedPermutation({4, 0, 2, 5, 1, 3}) == std::vector<int>{{1, 4, 2, 5, 0, 3}});
    }

    TEST_METHOD(inverting_twice_yields_the_original_permutation)
    {
        const auto permutation = std::vector<int>{{3, 1, 4, 0, 2}};

        REQUIRE(getInvertedPermutation(getInvertedPermutation(permutation)) == permutation);
    }

    TEST_METHOD(empty_inverted_permutation)
    {
        REQUIRE(getInvertedPermutation({}) == std::vector<int>{});
    }
};
