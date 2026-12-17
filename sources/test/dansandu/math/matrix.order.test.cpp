#include "dansandu/math/matrix.hpp"
#include "dansandu/radiance/radiance.hpp"

using dansandu::math::matrix::dynamic;
using dansandu::math::matrix::Matrix;
using dansandu::radiance::Tolerance;

TEST_CASE("matrix.order")
{
    SECTION("equality")
    {
        SECTION("static with static")
        {
            const auto a = Matrix<int, 2, 3>{{{1, 2, 3}, {11, 12, 13}}};

            const auto b = Matrix<int, 2, 3>{{{1, 2, 3}, {11, 12, 13}}};

            const auto c = Matrix<int, 2, 3>{{{1, 2, 3}, {11, -1, 13}}};

            REQUIRE(a == b);

            REQUIRE(a != c);
        }

        SECTION("mixed static with dynamic")
        {
            const auto a = Matrix<int, dynamic, 1>{{3, 5, 7}};

            const auto b = Matrix<int, 3, dynamic>{{3, 5, 7}};

            const auto c = Matrix<int>{{3, 5, 0}};

            REQUIRE(a == b);

            REQUIRE(a != c);
        }

        SECTION("dynamic with dynamic")
        {
            const auto a = Matrix<int>{{120, 105, 130, 150}};

            const auto b = Matrix<int>{{120, 105, 130, 150}};

            const auto c = Matrix<int>{{120, 105, 130, 0}};

            REQUIRE(a == b);

            REQUIRE(a != c);
        }
    }

    SECTION("strict order")
    {
        const auto a = Matrix<int>{{1, 2, 3}};

        const auto b = Matrix<int>{{5, 6, 7}};

        REQUIRE(a < b);

        REQUIRE(b > a);

        REQUIRE(!(b < a));

        REQUIRE(!(a > b));

        REQUIRE(!(a < a));

        REQUIRE(!(a > a));
    }

    SECTION("strict order requires all elements to be ordered")
    {
        const auto a = Matrix<int>{{1, 2, 3}};

        const auto b = Matrix<int>{{1, 6, 7}};

        REQUIRE(!(a < b));

        REQUIRE(!(b > a));
    }

    SECTION("non-strict order")
    {
        const auto a = Matrix<int>{{1, 2, 3}};

        const auto b = Matrix<int>{{1, 2, 5}};

        REQUIRE(a <= b);

        REQUIRE(!(b <= a));

        REQUIRE(b >= a);

        REQUIRE(!(a >= b));

        REQUIRE(a <= a);

        REQUIRE(a >= a);
    }

    SECTION("non-strict order requires all elements to be ordered")
    {
        const auto a = Matrix<int>{{1, 2, 3}};

        const auto b = Matrix<int>{{0, 0, 5}};

        REQUIRE(!(a <= b));

        REQUIRE(!(a >= b));

        REQUIRE(!(b <= a));

        REQUIRE(!(b >= a));
    }

    SECTION("tolerance requires all elements to be close")
    {
        const auto matrix = Matrix<double>{{{1.0, 2.0}, {3.0, 4.0}}};

        REQUIRE(matrix == Tolerance(Matrix<double>{{{1.0, 2.0}, {3.0, 4.0000001}}}));

        REQUIRE(!(matrix == Tolerance(Matrix<double>{{{1.0, 2.0}, {3.0, 4.1}}})));
    }
}
