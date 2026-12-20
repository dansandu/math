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

TEST_CASE("matrix.scalar_promotion")
{
    SECTION("integral matrix is promoted by floating point scalar")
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

    SECTION("promotion preserves static dimensions")
    {
        const auto matrix = Matrix<int, 1, 3>{{1, 2, 3}};

        static_assert(std::is_same_v<decltype(matrix * 0.5), Matrix<double, 1, 3>>);

        REQUIRE(matrix * 0.5 == Tolerance(Matrix<double, 1, 3>{{0.5, 1.0, 1.5}}));
    }

    SECTION("views are promoted to containers")
    {
        auto matrix = Matrix<int, 1, 3>{{1, 2, 3}};

        const auto expected = Matrix<double, 1, 3>{{0.5, 1.0, 1.5}};

        REQUIRE(MatrixView<int, 1, 3>{matrix} * 0.5 == Tolerance(expected));

        REQUIRE(ConstantMatrixView<int>{matrix} * 0.5 == Tolerance(expected));
    }

    SECTION("integral matrix with integral scalar is not promoted")
    {
        const auto matrix = Matrix<int>{{{1, 2}, {3, 4}}};

        static_assert(std::is_same_v<decltype(matrix * 2L), Matrix<int>>);

        REQUIRE(matrix / 2 == Matrix<int>{{{0, 1}, {1, 2}}});
    }

    SECTION("floating point matrix keeps its element type")
    {
        const auto matrix = Matrix<float>{{{1.0f, 2.0f}, {3.0f, 4.0f}}};

        static_assert(std::is_same_v<decltype(matrix * 2.0), Matrix<float>>);

        static_assert(std::is_same_v<decltype(matrix * 2), Matrix<float>>);

        const auto expected = Matrix<float>{{{2.0f, 4.0f}, {6.0f, 8.0f}}};

        REQUIRE(matrix * 2.0 == Tolerance(expected));

        REQUIRE(2 * matrix == Tolerance(expected));

        REQUIRE(!(matrix == Tolerance(expected)));
    }

    SECTION("normalized integral vector is promoted")
    {
        REQUIRE(normalized(Matrix<int, 1, 2>{{3, 4}}) == Tolerance(Matrix<double, 1, 2>{{0.6, 0.8}}));
    }

    SECTION("compound operators reject scalars that require promotion")
    {
        static_assert(!CompoundAssignable<Matrix<int>, double>);

        static_assert(!CompoundAssignable<const MatrixView<int>, float>);

        auto matrix = Matrix<float>{{1.0f, 2.0f}};

        matrix *= 2.0;

        matrix += 1;

        REQUIRE(matrix == Tolerance(Matrix<float>{{3.0f, 5.0f}}));
    }

    SECTION("compound operators accept an element of the matrix")
    {
        auto matrix = Matrix<int>{{2, 4, 6}};

        matrix /= matrix(0);

        REQUIRE(matrix == Matrix<int>{{1, 2, 3}});
    }
}
