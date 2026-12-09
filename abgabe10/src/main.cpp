#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <span>
#include <thread>

struct Arena {
    Arena(size_t n) {
        data = new std::byte[n];
        current = data;
        end = data + n;
    }

    std::byte* data = nullptr;
    std::byte* current = nullptr;
    std::byte* end = nullptr;

    constexpr static std::byte* align(std::byte* ptr, std::uintptr_t alignment) {
        const auto mask = (static_cast<std::uintptr_t>(1) << alignment) - 1;
        return reinterpret_cast<std::byte*>((reinterpret_cast<std::uintptr_t>(ptr) + mask) & ~mask);
    }

    struct Scope {
        Arena& arena;
        std::byte* start;

        template<typename T>
        std::span<T> allocN(size_t N) {
            assert(align(arena.current, alignof(T)) + N * sizeof(T) <= arena.end);

            auto* nc = align(arena.current, alignof(T));

            T* elements = reinterpret_cast<T*>(nc);

            nc += N * sizeof(T);
            arena.current = nc;

            for (size_t i = 0; i < N; ++i) {
                new (elements + i) T{};
            }

            return { elements, N };
        }

        ~Scope() {
            arena.current = start;
        }
    };

    Scope beginScope() {
        return { *this, current };
    }

    ~Arena() {
        delete[] data;
    }
};

size_t receiveCount();
void receive(int* ptr, size_t n);

int currentAvg(Arena& arena) {
    auto scope = arena.beginScope();

    auto ints = scope.allocN<int>(receiveCount());

    receive(ints.data(), ints.size());

    return std::accumulate(ints.begin(), ints.end(), 0ULL) / ints.size();
}

int main(int argc, char* argv[]) {
    Arena arena{ 64 * 1024 };

    while (true) {
        std::cout << "avg: " << currentAvg(arena) << '\n';

        std::this_thread::sleep_for(std::chrono::seconds{ 1 });
    }

    return 0;
}

// 1. Wo endet die Lifetime von ints?
// 2. Wieso wird Arena::align benötigt und wie funktioniert es?
// 3. Macht allocN<std::unique_ptr<T>> Sinn?

// Zum Testen

size_t receiveCount() {
    return 1024;
}

void receive(int* ptr, size_t n) {
    while (--n) {
        *ptr = rand();
        ++ptr;
    }
}
