#include "dansandu/math/matrix.hpp"
#include "dansandu/radiance/radiance.hpp"

#include <stdexcept>

using dansandu::math::matrix::ConstantMatrixView;
using dansandu::math::matrix::dynamic;
using dansandu::math::matrix::Matrix;
using dansandu::math::matrix::MatrixView;
using dansandu::math::matrix::Slicer;

TEST_CLASS(MatrixSubtractionTest)
{
public:
    TEST_METHOD(static_with_static)
    {
        const auto a = Matrix<int, 2, 2>{{{-59, 35}, {3, 0}}};

        const auto b = Matrix<int, 2, 2>{{{9, 34}, {29, 2}}};

        REQUIRE(a - b == (Matrix<int, 2, 2>{{{-68, 1}, {-26, -2}}}));
    }

    TEST_METHOD(static_with_dynamic)
    {
        const auto a = Matrix<int, 3, 1>{{10, 15, 20}};

        const auto b = Matrix<int>{{120, 105, 130}};

        REQUIRE(a - b == (Matrix<int, 3, 1>{{-110, -90, -110}}));
    }

    TEST_METHOD(static_with_dynamic_dimension_mismatch_throws)
    {
        const auto a = Matrix<int, 3, 1>{{10, 15, 20}};

        const auto b = Matrix<int>{{120, 105}};

        REQUIRE_THROW(std::logic_error, a - b);
    }

    TEST_METHOD(mixed_static_with_dynamic)
    {
        const auto a = Matrix<int, 1, dynamic>{{3, 5, 7}};

        const auto b = Matrix<int, dynamic, 3>{{10, 100, 1000}};

        REQUIRE(a - b == (Matrix<int, 1, dynamic>{{-7, -95, -993}}));
    }

    TEST_METHOD(mixed_static_with_dynamic_dimension_mismatch_throws)
    {
        const auto a = Matrix<int, 1, dynamic>{{3, 5}};

        const auto b = Matrix<int, dynamic, 3>{{10, 100, 1000}};

        REQUIRE_THROW(std::logic_error, a - b);
    }

    TEST_METHOD(dynamic_with_dynamic)
    {
        const auto a = Matrix<int>{{{1, 2}, {3, 4}}};

        const auto b = Matrix<int>{{{30, 40}, {50, 60}}};

        REQUIRE(a - b == Matrix<int>{{{-29, -38}, {-47, -56}}});
    }

    TEST_METHOD(dynamic_with_dynamic_dimension_mismatch_throws)
    {
        const auto a = Matrix<int>{{1, 2}};

        const auto b = Matrix<int>{{30, 40, 50}};

        REQUIRE_THROW(std::logic_error, a - b);
    }

    TEST_METHOD(view_with_view)
    {
        const auto matrix = Matrix<int>{{{1, 2, 3}, {4, 5, 6}}};

        const auto top = Slicer<0, 0, 1, 3>::slice(matrix);

        const auto bottom = Slicer<1, 0, 1, 3>::slice(matrix);

        REQUIRE(top - bottom == (Matrix<int, 1, 3>{{-3, -3, -3}}));

        REQUIRE(matrix == Matrix<int>{{{1, 2, 3}, {4, 5, 6}}});
    }

    TEST_METHOD(matrix_with_scalar)
    {
        const auto matrix = Matrix<int>{{{1, 2, 3}, {4, 5, 6}}};

        REQUIRE(matrix - 10 == Matrix<int>{{{-9, -8, -7}, {-6, -5, -4}}});

        REQUIRE(10 - matrix == Matrix<int>{{{9, 8, 7}, {6, 5, 4}}});

        REQUIRE(10 - ConstantMatrixView<int>{matrix} == Matrix<int>{{{9, 8, 7}, {6, 5, 4}}});
    }

    TEST_METHOD(compound_subtraction_of_container)
    {
        auto a = Matrix<int>{{{1, 2}, {3, 4}}};

        a -= Matrix<int, 2, 2>{{{10, 20}, {30, 40}}};

        REQUIRE(a == Matrix<int>{{{-9, -18}, {-27, -36}}});
    }

    TEST_METHOD(compound_subtraction_of_container_dimension_mismatch_throws)
    {
        auto a = Matrix<int>{{{1, 2}, {3, 4}}};

        REQUIRE_THROW(std::logic_error, (a -= Matrix<int>{{10, 20}}));

        REQUIRE(a == Matrix<int>{{{1, 2}, {3, 4}}});
    }

    TEST_METHOD(compound_subtraction_of_view)
    {
        auto matrix = Matrix<int, 3, 1>{{10, 15, 20}};

        const auto view = MatrixView<int>{matrix};

        view -= Matrix<int>{{120, 105, 130}};

        REQUIRE(matrix == (Matrix<int, 3, 1>{{-110, -90, -110}}));
    }

    TEST_METHOD(compound_subtraction_of_view_dimension_mismatch_throws)
    {
        auto matrix = Matrix<int>{{{1, 2}, {3, 4}}};

        const auto view = MatrixView<int>{matrix};

        REQUIRE_THROW(std::logic_error, (view -= Matrix<int>{{10, 20}}));
    }

    TEST_METHOD(compound_subtraction_of_scalar)
    {
        auto matrix = Matrix<int>{{{1, 2}, {3, 4}}};

        matrix -= 10;

        REQUIRE(matrix == Matrix<int>{{{-9, -8}, {-7, -6}}});

        const auto row = Slicer<1, 0, 1, 2>::slice(matrix);

        row -= 100;

        REQUIRE(matrix == Matrix<int>{{{-9, -8}, {-107, -106}}});
    }

    TEST_METHOD(additive_inverse_of_container)
    {
        const auto matrix = Matrix<int, 3, 1>{{1, 2, 3}};

        REQUIRE(-matrix == (Matrix<int, 3, 1>{{-1, -2, -3}}));
    }

    TEST_METHOD(additive_inverse_of_view)
    {
        const auto matrix = Matrix<int>{{{1, 2, 3}, {4, 5, 6}}};

        const auto view = Slicer<0, 1, 2, 2>::slice(matrix);

        REQUIRE(-view == (Matrix<int, 2, 2>{{{-2, -3}, {-5, -6}}}));

        REQUIRE(matrix == Matrix<int>{{{1, 2, 3}, {4, 5, 6}}});
    }
};
