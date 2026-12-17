#include "dansandu/math/matrix.hpp"
#include "dansandu/radiance/radiance.hpp"

#include <stdexcept>
#include <utility>

using dansandu::math::matrix::ConstantMatrixView;
using dansandu::math::matrix::Matrix;
using dansandu::math::matrix::MatrixView;
using dansandu::math::matrix::sliceRow;

TEST_CASE("matrix.reference_count")
{
    SECTION("view parameter outlives assignment to its matrix")
    {
        const auto transform = [](const ConstantMatrixView<int> matrix) { return matrix * 2; };

        const auto expected = Matrix<int>{{{2, 4, 6}, {8, 10, 12}}};

        auto matrix = Matrix<int>{{{1, 2, 3}, {4, 5, 6}}};

        matrix = transform(matrix);

        REQUIRE(matrix == expected);
    }

    SECTION("view is valid before assignment")
    {
        auto matrix = Matrix<int>{{{1, 2, 3}, {4, 5, 6}}};

        const auto view = sliceRow(matrix, 1);

        REQUIRE(view == Matrix<int>{{{4, 5, 6}}});
    }

    SECTION("view is invalidated by copy assignment")
    {
        auto matrix = Matrix<int>{{{1, 2, 3}, {4, 5, 6}}};
        const auto other = Matrix<int>{{{7, 8}}};

        const auto view = ConstantMatrixView<int>{matrix};

        matrix = other;

        REQUIRE_THROW(std::logic_error, view(0, 0));
        REQUIRE_THROW(std::logic_error, view.cbegin());
        REQUIRE_THROW(std::logic_error, view.data());
    }

    SECTION("view is invalidated by move assignment")
    {
        auto matrix = Matrix<int>{{{1, 2, 3}, {4, 5, 6}}};

        const auto view = MatrixView<int>{matrix};

        matrix = Matrix<int>{{{7, 8}}};

        REQUIRE_THROW(std::logic_error, view(0, 0));
        REQUIRE_THROW(std::logic_error, view.begin());
        REQUIRE_THROW(std::logic_error, view.data());
    }

    SECTION("view of moved from matrix is invalidated")
    {
        auto matrix = Matrix<int>{{{1, 2, 3}, {4, 5, 6}}};

        const auto view = ConstantMatrixView<int>{matrix};

        const auto other = Matrix<int>{std::move(matrix)};

        REQUIRE_THROW(std::logic_error, view(0, 0));
    }

    SECTION("copy of invalidated view is invalid")
    {
        auto matrix = Matrix<int>{{{1, 2, 3}, {4, 5, 6}}};

        const auto view = ConstantMatrixView<int>{matrix};

        matrix = Matrix<int>{{{7, 8}}};

        const auto copy = view;

        REQUIRE_THROW(std::logic_error, copy(0, 0));
        REQUIRE_THROW(std::logic_error, sliceRow(view, 0));
    }

    SECTION("view of static matrix stays valid after assignment")
    {
        auto matrix = Matrix<int, 2, 3>{{{1, 2, 3}, {4, 5, 6}}};

        const auto view = sliceRow(matrix, 1);

        matrix = Matrix<int, 2, 3>{{{7, 8, 9}, {10, 11, 12}}};

        REQUIRE(view == Matrix<int, 1, 3>{{{10, 11, 12}}});
    }
}
