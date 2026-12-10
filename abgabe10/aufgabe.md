## Code

```cpp
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <span>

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
    }

    return 0;
}
```

## Aufgaben

1. Wo endet die Lifetime von `ints`?  Bis wann ist es gültig die Werte zu lesen?
2. Wofür wird `Arena::align` benötigt und wie funktioniert es?
3. Macht `allocN<std::unique_ptr<T>>(size_t)` Sinn?

## Lösung

1. Die Lifetime von `ints` endet am Ende von `currentAvg(Arena&)`. Danach könnte ein anderes Objekt denselben Speicher beanspruchen.
2. Zugriff auf Speicher der dem Alignment des Types durch den der Zugriff geschieht nicht entspricht ist Undefined Behaviour. Manche CPUs unterstützen zu dem keinen unaligned-ten Zugriff. Wird eine Cachelinegrenze oder Pagegrenze überschritten kann der Speicherzugriff länger dauern, was bei aligned-then `int`'s nicht passieren kann.
3. Es macht keinen Sinn. Die Arena ruft keine Destruktoren auf und es würde so zu einem Speicherleck kommen. Die Arena eignet sich nur für "Plain Old Data".
