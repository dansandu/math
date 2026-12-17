#include "dansandu/math/matrix.hpp"
#include "dansandu/radiance/radiance.hpp"

using dansandu::math::matrix::Matrix;
using dansandu::math::matrix::Slicer;
using dansandu::math::matrix::transposed;

TEST_CLASS(MatrixTransposeTest)
{
public:
    TEST_METHOD(row_vector)
    {
        const auto matrix = Matrix<int, 1, 4>{{7, 11, 13, 17}};

        REQUIRE(transposed(matrix) == (Matrix<int, 4, 1>{{7, 11, 13, 17}}));
    }

    TEST_METHOD(column_vector)
    {
        const auto matrix = Matrix<int>{{1, 2, 3}};

        REQUIRE(transposed(matrix) == (Matrix<int, 1, 3>{{1, 2, 3}}));
    }

    TEST_METHOD(square_matrix)
    {
        const auto matrix = Matrix<int>{{{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}};

        REQUIRE(transposed(matrix) == (Matrix<int, 3, 3>{{{1, 4, 7}, {2, 5, 8}, {3, 6, 9}}}));
    }

    TEST_METHOD(rectangular_matrix_assigned_to_itself)
    {
        auto matrix = Matrix<int>{{{1, 2}, {3, 4}, {5, 6}}};

        matrix = transposed(matrix);

        REQUIRE(matrix == Matrix<int>{{{1, 3, 5}, {2, 4, 6}}});
    }

    TEST_METHOD(view)
    {
        const auto matrix = Matrix<int>{{{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}};

        const auto view = Slicer<0, 1, 2, 2>::slice(matrix);

        REQUIRE(transposed(view) == (Matrix<int, 2, 2>{{{2, 5}, {3, 6}}}));
    }

    TEST_METHOD(transposing_twice_yields_the_original_matrix)
    {
        const auto matrix = Matrix<int, 2, 3>{{{1, 2, 3}, {4, 5, 6}}};

        REQUIRE(transposed(transposed(matrix)) == matrix);
    }
};
