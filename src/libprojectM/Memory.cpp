#include <projectM-4/memory.h>

#include <atomic>
#include <cstdlib>
#include <cstring>

namespace {

std::atomic<projectm_malloc_fn> g_malloc{nullptr};
std::atomic<projectm_realloc_fn> g_realloc{nullptr};
std::atomic<projectm_free_fn> g_free{nullptr};

extern "C" void projectm_eval_set_memory_functions(
    void* (*malloc_fn)(size_t),
    void* (*realloc_fn)(void*, size_t),
    void (*free_fn)(void*));

} // namespace

extern "C" {

void projectm_set_memory_functions(projectm_malloc_fn malloc_fn,
                                   projectm_realloc_fn realloc_fn,
                                   projectm_free_fn free_fn)
{
    g_malloc.store(malloc_fn, std::memory_order_release);
    g_realloc.store(realloc_fn, std::memory_order_release);
    g_free.store(free_fn, std::memory_order_release);
    projectm_eval_set_memory_functions(malloc_fn, realloc_fn, free_fn);
}

void* projectm_malloc(size_t size)
{
    const auto fn = g_malloc.load(std::memory_order_acquire);
    if (fn) return fn(size ? size : 1);
    return std::malloc(size ? size : 1);
}

void* projectm_calloc(size_t count, size_t size)
{
    if (size != 0 && count > size_t(-1) / size) return nullptr;
    const size_t bytes = count * size;
    void* ptr = projectm_malloc(bytes);
    if (ptr) std::memset(ptr, 0, bytes);
    return ptr;
}

void* projectm_realloc(void* ptr, size_t size)
{
    const auto fn = g_realloc.load(std::memory_order_acquire);
    if (fn) return fn(ptr, size ? size : 1);
    return std::realloc(ptr, size ? size : 1);
}

void projectm_free(void* ptr)
{
    if (!ptr) return;
    const auto fn = g_free.load(std::memory_order_acquire);
    if (fn) fn(ptr);
    else std::free(ptr);
}

} // extern "C"
