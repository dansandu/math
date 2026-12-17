#include "dansandu/math/matrix.hpp"
#include "dansandu/radiance/radiance.hpp"

#include <stdexcept>
#include <utility>

using dansandu::math::matrix::ConstantMatrixView;
using dansandu::math::matrix::Matrix;
using dansandu::math::matrix::MatrixView;
using dansandu::math::matrix::sliceRow;

TEST_CLASS(MatrixReferenceCountTest)
{
public:
    TEST_METHOD(view_parameter_outlives_assignment_to_its_matrix)
    {
        const auto transform = [](const ConstantMatrixView<int> matrix) { return matrix * 2; };

        matrix_ = transform(matrix_);

        REQUIRE(matrix_ == Matrix<int>{{{2, 4, 6}, {8, 10, 12}}});
    }

    TEST_METHOD(view_is_invalidated_by_copy_assignment)
    {
        const auto other = Matrix<int>{{{7, 8}}};

        const auto view = ConstantMatrixView<int>{matrix_};

        matrix_ = other;

        REQUIRE_THROW(std::logic_error, view(0, 0));

        REQUIRE_THROW(std::logic_error, view.cbegin());

        REQUIRE_THROW(std::logic_error, view.data());
    }

    TEST_METHOD(view_is_invalidated_by_move_assignment)
    {
        const auto view = MatrixView<int>{matrix_};

        matrix_ = Matrix<int>{{{7, 8}}};

        REQUIRE_THROW(std::logic_error, view(0, 0));

        REQUIRE_THROW(std::logic_error, view.begin());

        REQUIRE_THROW(std::logic_error, view.data());
    }

    TEST_METHOD(view_of_moved_from_matrix_is_invalidated)
    {
        const auto view = ConstantMatrixView<int>{matrix_};

        const auto other = Matrix<int>{std::move(matrix_)};

        REQUIRE_THROW(std::logic_error, view(0, 0));
    }

    TEST_METHOD(view_of_move_assigned_from_matrix_is_invalidated)
    {
        auto assignee = Matrix<int>{};

        const auto view = sliceRow(matrix_, 0);

        assignee = std::move(matrix_);

        REQUIRE_THROW(std::logic_error, view.x());
    }

    TEST_METHOD(copy_of_invalidated_view_is_invalid)
    {
        const auto view = ConstantMatrixView<int>{matrix_};

        matrix_ = Matrix<int>{{{7, 8}}};

        const auto copy = view;

        REQUIRE_THROW(std::logic_error, copy(0, 0));

        REQUIRE_THROW(std::logic_error, sliceRow(view, 0));
    }

    TEST_METHOD(view_created_after_assignment_is_valid)
    {
        matrix_ = Matrix<int>{{{7, 8}}};

        const auto view = ConstantMatrixView<int>{matrix_};

        REQUIRE(view == Matrix<int>{{{7, 8}}});
    }

    TEST_METHOD(view_of_static_stack_matrix_stays_valid_after_assignment)
    {
        auto matrix = Matrix<int, 2, 3>{{{1, 2, 3}, {4, 5, 6}}};

        const auto view = sliceRow(matrix, 1);

        matrix = Matrix<int, 2, 3>{{{7, 8, 9}, {10, 11, 12}}};

        REQUIRE(view == (Matrix<int, 1, 3>{{{10, 11, 12}}}));
    }

private:
    Matrix<int> matrix_ = Matrix<int>{{{1, 2, 3}, {4, 5, 6}}};
};
