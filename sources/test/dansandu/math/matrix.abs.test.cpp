#include "dansandu/math/matrix.hpp"
#include "dansandu/radiance/radiance.hpp"

using dansandu::math::matrix::abs;
using dansandu::math::matrix::Matrix;
using dansandu::math::matrix::Slicer;
using dansandu::radiance::Tolerance;

TEST_CLASS(MatrixAbsTest)
{
public:
    TEST_METHOD(container)
    {
        const auto matrix = Matrix<int>{{{-1, 2, 3}, {4, -5, 6}, {-7, -8, -9}}};

        REQUIRE(abs(matrix) == Matrix<int>{{{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}});
    }

    TEST_METHOD(view_does_not_modify_the_source)
    {
        const auto matrix = Matrix<int>{{{-1, 2, 3}, {4, -5, 6}}};

        REQUIRE(abs(Slicer<0, 0, 2, 2>::slice(matrix)) == (Matrix<int, 2, 2>{{{1, 2}, {4, 5}}}));

        REQUIRE(matrix == Matrix<int>{{{-1, 2, 3}, {4, -5, 6}}});
    }

    TEST_METHOD(floating_point)
    {
        const auto result = abs(Matrix<double, 1, 2>{{-1.5, 2.5}});

        REQUIRE(result.x() == Tolerance(1.5));

        REQUIRE(result.y() == Tolerance(2.5));
    }
};
