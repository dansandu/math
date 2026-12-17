#include "dansandu/math/matrix.hpp"
#include "dansandu/radiance/radiance.hpp"

using dansandu::math::matrix::identity;
using dansandu::math::matrix::Matrix;

TEST_CLASS(MatrixIdentityTest)
{
public:
    TEST_METHOD(dynamic_square)
    {
        REQUIRE(identity<int>(3) == Matrix<int>{{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}});
    }

    TEST_METHOD(dynamic_rectangular)
    {
        REQUIRE(identity<int>(2, 1) == Matrix<int>{{1, 0}});

        REQUIRE(identity<int>(2, 3) == Matrix<int>{{{1, 0, 0}, {0, 1, 0}}});
    }

    TEST_METHOD(static_square)
    {
        REQUIRE(identity<int, 3>() == (Matrix<int, 3, 3>{{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}}));
    }

    TEST_METHOD(static_rectangular)
    {
        REQUIRE(identity<int, 3, 2>() == (Matrix<int, 3, 2>{{{1, 0}, {0, 1}, {0, 0}}}));
    }

    TEST_METHOD(identity_is_neutral_for_multiplication)
    {
        const auto matrix = Matrix<int, 2, 3>{{{1, 2, 3}, {4, 5, 6}}};

        REQUIRE(identity<int, 2>() * matrix == matrix);

        REQUIRE(matrix * identity<int, 3>() == matrix);
    }
};
