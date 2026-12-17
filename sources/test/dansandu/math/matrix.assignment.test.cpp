#include "dansandu/math/matrix.hpp"
#include "dansandu/radiance/radiance.hpp"

#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

using dansandu::math::matrix::ConstantMatrixView;
using dansandu::math::matrix::Matrix;
using dansandu::math::matrix::MatrixView;
using dansandu::math::matrix::Slicer;

TEST_CLASS(MatrixAssignmentTest)
{
public:
    TEST_METHOD(static_container_copy_assignment)
    {
        const auto assigned = Matrix<int, 2, 3>{{{1, 2, 3}, {4, 5, 6}}};

        auto assignee = Matrix<int, 2, 3>{{{10, 20, 30}, {40, 50, 60}}};

        assignee = assigned;

        REQUIRE(assignee == assigned);
    }

    TEST_METHOD(static_container_move_assignment)
    {
        REQUIRE(std::is_nothrow_move_assignable_v<Matrix<int, 2, 3>>);

        REQUIRE(std::is_nothrow_move_assignable_v<Matrix<int, 3, 4>>);

        auto assigned = Matrix<int, 3, 4>{{{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}}};

        auto assignee = Matrix<int, 3, 4>{};

        assignee = std::move(assigned);

        REQUIRE(assignee == Matrix<int, 3, 4>{{{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}}});

        REQUIRE(assigned == Matrix<int, 3, 4>{});
    }

    TEST_METHOD(dynamic_container_copy_assignment_resizes_the_assignee)
    {
        const auto assigned = Matrix<int>{{{1, 2, 3}, {4, 5, 6}}};

        auto assignee = Matrix<int>{{{10, 11}, {12, 13}, {14, 15}}};

        assignee = assigned;

        REQUIRE(assignee.rowCount() == 2);

        REQUIRE(assignee.columnCount() == 3);

        REQUIRE(assignee == assigned);
    }

    TEST_METHOD(dynamic_container_move_assignment_empties_the_source)
    {
        REQUIRE(std::is_nothrow_move_assignable_v<Matrix<int>>);

        auto assigned = Matrix<int>{{{1, 2, 3}, {4, 5, 6}}};

        auto assignee = Matrix<int>{{{10, 11}, {12, 13}, {14, 15}}};

        assignee = std::move(assigned);

        REQUIRE(assignee == Matrix<int>{{{1, 2, 3}, {4, 5, 6}}});

        REQUIRE(assigned.rowCount() == 0);

        REQUIRE(assigned.columnCount() == 0);

        REQUIRE(std::vector<int>{assigned.cbegin(), assigned.cend()}.empty());
    }

    TEST_METHOD(constant_view_assignment_rebinds_the_view)
    {
        REQUIRE(std::is_nothrow_move_assignable_v<ConstantMatrixView<int>>);

        const auto a = Matrix<int>{{{1, 2, 3}, {4, 5, 6}}};

        const auto b = Matrix<int>{{{1, 2}, {3, 4}}};

        auto view = ConstantMatrixView<int>{a};

        view = b;

        REQUIRE(view.rowCount() == 2);

        REQUIRE(view.columnCount() == 2);

        REQUIRE(view == b);
    }

    TEST_METHOD(view_assignment_rebinds_the_view_without_modifying_the_data)
    {
        REQUIRE(std::is_nothrow_move_assignable_v<MatrixView<int, 2, 3>>);

        auto a = Matrix<int, 2, 3>{{{1, 2, 3}, {4, 5, 6}}};

        auto b = Matrix<int, 2, 3>{{{10, 20, 30}, {40, 50, 60}}};

        auto view = MatrixView<int, 2, 3>{a};

        view = b;

        REQUIRE(view == b);

        REQUIRE(a == Matrix<int, 2, 3>{{{1, 2, 3}, {4, 5, 6}}});

        view(0, 0) = 100;

        REQUIRE(b == Matrix<int, 2, 3>{{{100, 20, 30}, {40, 50, 60}}});
    }

    TEST_METHOD(deep_copy_modifies_the_viewed_data)
    {
        auto matrix = Matrix<int>{{{1, 2, 3}, {4, 5, 6}}};

        const auto view = Slicer<0, 1, 2, 2>::slice(matrix);

        view.deepCopy(Matrix<int, 2, 2>{{{20, 30}, {50, 60}}});

        REQUIRE(matrix == Matrix<int>{{{1, 20, 30}, {4, 50, 60}}});
    }

    TEST_METHOD(deep_copy_with_mismatched_dimensions_throws)
    {
        auto matrix = Matrix<int>{{{1, 2, 3}, {4, 5, 6}}};

        const auto view = MatrixView<int>{matrix};

        REQUIRE_THROW(std::logic_error, view.deepCopy(Matrix<int>{{{1, 2}, {3, 4}}}));

        REQUIRE(matrix == Matrix<int>{{{1, 2, 3}, {4, 5, 6}}});
    }
};
