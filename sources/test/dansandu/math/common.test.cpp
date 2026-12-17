#include "dansandu/math/common.hpp"
#include "dansandu/radiance/radiance.hpp"

using dansandu::math::close;
using dansandu::math::pi;
using dansandu::math::QuadraticEquation;
using dansandu::radiance::Tolerance;

TEST_CLASS(CommonTest)
{
public:
    TEST_METHOD(values_within_tolerance_are_close)
    {
        REQUIRE(close(0.0001, 0.0005, 0.0, 1.0e-3));

        REQUIRE(close(100.0, 100.05, 1.0e-3, 0.0));
    }

    TEST_METHOD(values_outside_tolerance_are_not_close)
    {
        REQUIRE(!close(0.001, -0.0005, 0.0, 1.0e-3));

        REQUIRE(!close(100.0, 100.5, 1.0e-3, 0.0));
    }

    TEST_METHOD(pi)
    {
        REQUIRE(pi<double> == Tolerance(3.14159265358979));

        REQUIRE(pi<float> == Tolerance(3.1415927f));
    }

    TEST_METHOD(quadratic_equation_with_distinct_roots)
    {
        const auto equation = QuadraticEquation<double>{1.0, -3.0, 2.0};

        REQUIRE(equation.hasRealSolutions());

        const auto [first, second] = equation.getRoots();

        REQUIRE(first == Tolerance(1.0));

        REQUIRE(second == Tolerance(2.0));
    }

    TEST_METHOD(quadratic_equation_with_double_root)
    {
        const auto equation = QuadraticEquation<double>{1.0, 4.0, 4.0};

        REQUIRE(equation.hasRealSolutions());

        const auto [first, second] = equation.getRoots();

        REQUIRE(first == Tolerance(-2.0));

        REQUIRE(second == Tolerance(-2.0));
    }

    TEST_METHOD(quadratic_equation_without_real_roots)
    {
        const auto equation = QuadraticEquation<double>{1.0, 0.0, 1.0};

        REQUIRE(!equation.hasRealSolutions());
    }
};
