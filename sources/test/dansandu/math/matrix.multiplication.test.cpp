#include "dansandu/math/matrix.hpp"
#include "dansandu/radiance/radiance.hpp"

#include <stdexcept>

using dansandu::math::matrix::ConstantMatrixView;
using dansandu::math::matrix::dynamic;
using dansandu::math::matrix::Matrix;
using dansandu::math::matrix::MatrixView;
using dansandu::math::matrix::Slicer;

TEST_CLASS(MatrixMultiplicationTest)
{
public:
    TEST_METHOD(static_with_static)
    {
        const auto a = Matrix<int, 2, 3>{{{3, 5, 7}, {11, 13, 17}}};

        const auto b = Matrix<int, 3, 1>{{23, 29, 31}};

        REQUIRE(a * b == (Matrix<int, 2, 1>{{431, 1157}}));
    }

    TEST_METHOD(mixed_static_with_dynamic)
    {
        const auto a = Matrix<int, 2, dynamic>{{{3, 5, 7}, {11, 13, 17}}};

        const auto b = Matrix<int, 3, 1>{{23, 29, 31}};

        REQUIRE(a * b == (Matrix<int, 2, 1>{{431, 1157}}));
    }

    TEST_METHOD(mixed_static_with_dynamic_dimension_mismatch_throws)
    {
        const auto a = Matrix<int, 2, dynamic>{{{3, 5, 7, 7}, {11, 13, 17, 17}}};

        const auto b = Matrix<int, 3, 1>{{23, 29, 31}};

        REQUIRE_THROW(std::logic_error, a * b);
    }

    TEST_METHOD(dynamic_with_dynamic)
    {
        const auto a = Matrix<int>{{{1, 2}, {3, 4}, {5, 6}}};

        const auto b = Matrix<int>{{{3, 1}, {5, -1}}};

        REQUIRE(a * b == Matrix<int>{{{13, -1}, {29, -1}, {45, -1}}});
    }

    TEST_METHOD(dynamic_with_dynamic_dimension_mismatch_throws)
    {
        const auto a = Matrix<int, 1, dynamic>{{3, 5}};

        const auto b = Matrix<int, dynamic, 2>{{{1, 2}, {3, 4}, {5, 6}}};

        REQUIRE_THROW(std::logic_error, a * b);
    }

    TEST_METHOD(view_with_container)
    {
        const auto matrix = Matrix<int, 3, 4>{{{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}}};

        const auto view = Slicer<1, 1, 1, 3>::slice(matrix);

        const auto other = Matrix<int, 3, 2>{{{10, 100}, {20, 200}, {30, 300}}};

        REQUIRE(view * other == (Matrix<int, 1, 2>{{440, 4400}}));
    }

    TEST_METHOD(matrix_with_scalar)
    {
        const auto matrix = Matrix<int, 1, 4>{{1, 2, 3, 4}};

        const auto expected = Matrix<int, 1, 4>{{5, 10, 15, 20}};

        REQUIRE(matrix * 5 == expected);

        REQUIRE(5 * matrix == expected);

        REQUIRE(Matrix<int>{{{1, 2}, {3, 4}}} * 3 == Matrix<int>{{{3, 6}, {9, 12}}});
    }

    TEST_METHOD(view_with_scalar)
    {
        auto matrix = Matrix<int, 1, 4>{{1, 2, 3, 4}};

        const auto expected = Matrix<int, 1, 4>{{5, 10, 15, 20}};

        REQUIRE(MatrixView<int, 1, 4>{matrix} * 5 == expected);

        REQUIRE(5 * ConstantMatrixView<int>{matrix} == expected);

        REQUIRE(matrix == (Matrix<int, 1, 4>{{1, 2, 3, 4}}));
    }

    TEST_METHOD(compound_multiplication_with_scalar)
    {
        auto matrix = Matrix<int>{{{1, 2}, {3, 4}}};

        matrix *= 2;

        REQUIRE(matrix == Matrix<int>{{{2, 4}, {6, 8}}});

        const auto column = Slicer<0, 1, 2, 1>::slice(matrix);

        column *= 10;

        REQUIRE(matrix == Matrix<int>{{{2, 40}, {6, 80}}});
    }

    TEST_METHOD(division_by_scalar)
    {
        const auto matrix = Matrix<int>{{{6, 7}, {8, 9}}};

        REQUIRE(matrix / 2 == Matrix<int>{{{3, 3}, {4, 4}}});

        REQUIRE(Slicer<1, 0, 1, 2>::slice(matrix) / 4 == (Matrix<int, 1, 2>{{2, 2}}));
    }

    TEST_METHOD(compound_division_by_scalar)
    {
        auto matrix = Matrix<int>{{{10, 20}, {30, 40}}};

        matrix /= 10;

        REQUIRE(matrix == Matrix<int>{{{1, 2}, {3, 4}}});

        const auto row = Slicer<1, 0, 1, 2>::slice(matrix);

        row /= 3;

        REQUIRE(matrix == Matrix<int>{{{1, 2}, {1, 1}}});
    }
};
