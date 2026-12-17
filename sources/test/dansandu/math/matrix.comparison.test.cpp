#include "dansandu/math/matrix.hpp"
#include "dansandu/radiance/radiance.hpp"

#include <stdexcept>

using dansandu::math::matrix::ConstantMatrixView;
using dansandu::math::matrix::dynamic;
using dansandu::math::matrix::Matrix;
using dansandu::math::matrix::Slicer;
using dansandu::radiance::Tolerance;

TEST_CLASS(MatrixComparisonTest)
{
public:
    TEST_METHOD(static_with_static)
    {
        REQUIRE(staticMatrix_ == (Matrix<int, 3, 2>{{{11, 13}, {17, 19}, {23, 29}}}));

        REQUIRE(staticMatrix_ != (Matrix<int, 3, 2>{{{11, 13}, {17, 19}, {23, 0}}}));
    }

    TEST_METHOD(static_with_dynamic_rows)
    {
        REQUIRE(staticMatrix_ == (Matrix<int, dynamic, 2>{{{11, 13}, {17, 19}, {23, 29}}}));

        REQUIRE(staticMatrix_ != (Matrix<int, dynamic, 2>{{{11, 13}, {0, 19}, {23, 29}}}));
    }

    TEST_METHOD(static_with_dynamic_columns)
    {
        REQUIRE(staticMatrix_ == (Matrix<int, 3, dynamic>{{{11, 13}, {17, 19}, {23, 29}}}));

        REQUIRE(staticMatrix_ != (Matrix<int, 3, dynamic>{{{0, 13}, {17, 19}, {23, 29}}}));
    }

    TEST_METHOD(static_with_dynamic)
    {
        REQUIRE(staticMatrix_ == Matrix<int>{{{11, 13}, {17, 19}, {23, 29}}});

        REQUIRE(staticMatrix_ != Matrix<int>{{{11, 13}, {17, 19}, {23, 0}}});
    }

    TEST_METHOD(dynamic_with_dynamic)
    {
        const auto matrix = Matrix<int>{{{31, 37, 41}, {43, 47, 53}}};

        REQUIRE(matrix == Matrix<int>{{{31, 37, 41}, {43, 47, 53}}});

        REQUIRE(matrix != Matrix<int>{{{31, 37, 41}, {43, 0, 53}}});
    }

    TEST_METHOD(view_with_container)
    {
        const auto view = Slicer<1, 0, 2, 2>::slice(staticMatrix_);

        REQUIRE(view == (Matrix<int, 2, 2>{{{17, 19}, {23, 29}}}));

        REQUIRE(view != (Matrix<int, 2, 2>{{{17, 19}, {23, 0}}}));

        REQUIRE(ConstantMatrixView<int>{staticMatrix_} == staticMatrix_);
    }

    TEST_METHOD(equality_with_mismatched_dimensions_throws)
    {
        const auto a = Matrix<int>{{1, 2}};

        const auto b = Matrix<int>{{1, 2, 3}};

        REQUIRE_THROW(std::logic_error, a == b);

        REQUIRE_THROW(std::logic_error, a != b);

        REQUIRE_THROW(std::logic_error, staticMatrix_ == a);
    }

    TEST_METHOD(strict_order)
    {
        const auto a = Matrix<int>{{1, 2, 3}};

        const auto b = Matrix<int>{{5, 6, 7}};

        REQUIRE(a < b);

        REQUIRE(!(b < a));

        REQUIRE(b > a);

        REQUIRE(!(a > b));

        REQUIRE(!(a < a));

        REQUIRE(!(a > a));
    }

    TEST_METHOD(strict_order_requires_all_elements_to_be_ordered)
    {
        const auto a = Matrix<int>{{1, 2, 3}};

        const auto b = Matrix<int>{{1, 6, 7}};

        REQUIRE(!(a < b));

        REQUIRE(!(b > a));
    }

    TEST_METHOD(non_strict_order)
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

    TEST_METHOD(non_strict_order_requires_all_elements_to_be_ordered)
    {
        const auto a = Matrix<int>{{1, 2, 3}};

        const auto b = Matrix<int>{{0, 0, 5}};

        REQUIRE(!(a <= b));

        REQUIRE(!(a >= b));

        REQUIRE(!(b <= a));

        REQUIRE(!(b >= a));
    }

    TEST_METHOD(tolerance_requires_all_elements_to_be_close)
    {
        const auto matrix = Matrix<double>{{{1.0, 2.0}, {3.0, 4.0}}};

        REQUIRE(matrix == Tolerance(Matrix<double>{{{1.0, 2.0}, {3.0, 4.0000001}}}));

        REQUIRE(!(matrix == Tolerance(Matrix<double>{{{1.0, 2.0}, {3.0, 4.1}}})));
    }

    TEST_METHOD(order_with_mismatched_dimensions_throws)
    {
        const auto a = Matrix<int>{{1, 2}};

        const auto b = Matrix<int>{{1, 2, 3}};

        REQUIRE_THROW(std::logic_error, a < b);

        REQUIRE_THROW(std::logic_error, a > b);

        REQUIRE_THROW(std::logic_error, a <= b);

        REQUIRE_THROW(std::logic_error, a >= b);
    }

private:
    const Matrix<int, 3, 2> staticMatrix_ = Matrix<int, 3, 2>{{{11, 13}, {17, 19}, {23, 29}}};
};
