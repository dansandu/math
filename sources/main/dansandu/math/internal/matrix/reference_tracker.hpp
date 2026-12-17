#pragma once

#include "dansandu/journey/exception.hpp"
#include "dansandu/journey/logging.hpp"

#include <cstddef>
#include <exception>
#include <stacktrace>
#include <stdexcept>

namespace dansandu::math::matrix
{

// Tracks the matrix views that reference a matrix container. The reference count must be zero when the container is
// destroyed. The generation is incremented whenever the container data is replaced, which invalidates all existing
// views. Invalidated views can still be safely destroyed, but using them throws an exception. This allows views to
// outlive an assignment to their container, which happens, for example, when the lifetime of a function parameter
// ends at the end of the enclosing full-expression instead of when the function returns.
struct ReferenceTracker
{
    int referenceCount = 0;
    std::size_t generation = 0;
};

inline void checkNoViewsReference(const ReferenceTracker& tracker) noexcept
{
    if (tracker.referenceCount != 0)
    {
        LOG_CRITICAL("matrix container destroyed while ", tracker.referenceCount,
                     " matrix view(s) still reference it -- terminating\n", std::to_string(std::stacktrace::current()));
        std::terminate();
    }
}

inline void checkViewIsValid(const ReferenceTracker* const tracker, const std::size_t generation)
{
    if (tracker->generation != generation)
    {
        THROW(std::logic_error, "matrix view was invalidated because its matrix container was assigned to or moved");
    }
}

}
