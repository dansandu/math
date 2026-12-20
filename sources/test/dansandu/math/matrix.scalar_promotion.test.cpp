#include "dansandu/math/matrix.hpp"
#include "dansandu/radiance/radiance.hpp"

#include <type_traits>

using dansandu::math::matrix::ConstantMatrixView;
using dansandu::math::matrix::Matrix;
using dansandu::math::matrix::MatrixView;
using dansandu::math::matrix::normalized;
using dansandu::radiance::Tolerance;

namespace
{

template<typename M, typename U>
concept CompoundAssignable = requires(M& matrix, const U scalar) { matrix += scalar; } ||
                             requires(M& matrix, const U scalar) { matrix -= scalar; } ||
                             requires(M& matrix, const U scalar) { matrix *= scalar; } ||
                             requires(M& matrix, const U scalar) { matrix /= scalar; };

}

TEST_CLASS(MatrixScalarPromotionTest)
{
public:
    TEST_METHOD(integral_matrix_is_promoted_by_floating_point_scalar)
    {
        const auto matrix = Matrix<int>{{{1, 2}, {3, 4}}};

        static_assert(std::is_same_v<decltype(matrix * 0.5), Matrix<double>>);

        static_assert(std::is_same_v<decltype(matrix * 0.5f), Matrix<float>>);

        REQUIRE(matrix * 0.5 == Tolerance(Matrix<double>{{{0.5, 1.0}, {1.5, 2.0}}}));

        REQUIRE(0.5 * matrix == Tolerance(Matrix<double>{{{0.5, 1.0}, {1.5, 2.0}}}));

        REQUIRE(matrix / 2.0 == Tolerance(Matrix<double>{{{0.5, 1.0}, {1.5, 2.0}}}));

        REQUIRE(matrix + 0.5 == Tolerance(Matrix<double>{{{1.5, 2.5}, {3.5, 4.5}}}));

        REQUIRE(0.5 + matrix == Tolerance(Matrix<double>{{{1.5, 2.5}, {3.5, 4.5}}}));

        REQUIRE(matrix - 0.5 == Tolerance(Matrix<double>{{{0.5, 1.5}, {2.5, 3.5}}}));

        REQUIRE(0.5 - matrix == Tolerance(Matrix<double>{{{-0.5, -1.5}, {-2.5, -3.5}}}));
    }

    TEST_METHOD(promotion_preserves_static_dimensions)
    {
        const auto matrix = Matrix<int, 1, 3>{{1, 2, 3}};

        static_assert(std::is_same_v<decltype(matrix * 0.5), Matrix<double, 1, 3>>);

        REQUIRE(matrix * 0.5 == Tolerance(Matrix<double, 1, 3>{{0.5, 1.0, 1.5}}));
    }

    TEST_METHOD(views_are_promoted_to_containers)
    {
        auto matrix = Matrix<int, 1, 3>{{1, 2, 3}};

        const auto expected = Matrix<double, 1, 3>{{0.5, 1.0, 1.5}};

        REQUIRE(MatrixView<int, 1, 3>{matrix} * 0.5 == Tolerance(expected));

        REQUIRE(ConstantMatrixView<int>{matrix} * 0.5 == Tolerance(expected));
    }

    TEST_METHOD(integral_matrix_with_integral_scalar_is_not_promoted)
    {
        const auto matrix = Matrix<int>{{{1, 2}, {3, 4}}};

        static_assert(std::is_same_v<decltype(matrix * 2L), Matrix<int>>);

        REQUIRE(matrix / 2 == Matrix<int>{{{0, 1}, {1, 2}}});
    }

    TEST_METHOD(floating_point_matrix_keeps_its_element_type)
    {
        const auto matrix = Matrix<float>{{{1.0f, 2.0f}, {3.0f, 4.0f}}};

        static_assert(std::is_same_v<decltype(matrix * 2.0), Matrix<float>>);

        static_assert(std::is_same_v<decltype(matrix * 2), Matrix<float>>);

        const auto expected = Matrix<float>{{{2.0f, 4.0f}, {6.0f, 8.0f}}};

        REQUIRE(matrix * 2.0 == Tolerance(expected));

        REQUIRE(2 * matrix == Tolerance(expected));

        REQUIRE(!(matrix == Tolerance(expected)));
    }

    TEST_METHOD(normalized_integral_vector_is_promoted)
    {
        REQUIRE(normalized(Matrix<int, 1, 2>{{3, 4}}) == Tolerance(Matrix<double, 1, 2>{{0.6, 0.8}}));
    }

    TEST_METHOD(compound_operators_reject_scalars_that_require_promotion)
    {
        static_assert(!CompoundAssignable<Matrix<int>, double>);

        static_assert(!CompoundAssignable<const MatrixView<int>, float>);

        auto matrix = Matrix<float>{{1.0f, 2.0f}};

        matrix *= 2.0;

        matrix += 1;

        REQUIRE(matrix == Tolerance(Matrix<float>{{3.0f, 5.0f}}));
    }

    TEST_METHOD(compound_operators_accept_an_element_of_the_matrix)
    {
        auto matrix = Matrix<int>{{2, 4, 6}};

        matrix /= matrix(0);

        REQUIRE(matrix == Matrix<int>{{1, 2, 3}});
    }
};
