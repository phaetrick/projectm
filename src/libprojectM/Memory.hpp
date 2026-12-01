#pragma once

#include <projectM-4/memory.h>

#include <cstddef>
#include <new>
#include <type_traits>

namespace libprojectM {

/**
 * STL allocator backed by projectM's installed C allocation hooks.
 */
template <typename T>
struct Allocator {
    using value_type = T;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;
    using propagate_on_container_move_assignment = std::true_type;
    using is_always_equal = std::true_type;

    template <typename U>
    struct rebind { using other = Allocator<U>; };

    Allocator() noexcept = default;
    template <typename U>
    Allocator(const Allocator<U>&) noexcept {}

    T* allocate(size_type count) {
        void* ptr = projectm_malloc(count * sizeof(T));
        if (!ptr) throw std::bad_alloc();
        return static_cast<T*>(ptr);
    }

    void deallocate(T* ptr, size_type) noexcept {
        projectm_free(ptr);
    }

    template <typename U>
    bool operator==(const Allocator<U>&) const noexcept { return true; }
    template <typename U>
    bool operator!=(const Allocator<U>&) const noexcept { return false; }
};

} // namespace libprojectM
