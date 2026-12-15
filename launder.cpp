#include <cstddef>
#include <new>
#include <iostream>

struct Item {
    const int id;
};

int arr[4];
int main() {
    alignas(Item) std::byte storage[sizeof(Item)];
    new (&storage) Item{1};

    // Accessing through a raw cast without laundering is UB; use the laundered pointer:
    Item* ptr = std::launder(reinterpret_cast<Item*>(&storage));
    int x = ptr->id; // OK: 1

    std::cout << "x: " << x << "\n"
            << "storage ptr: " << storage << "\n"
            << "&storage: " << &storage << "\n"
            << "ptr: " << ptr << "\n";


    std::cout << "arr: " << arr << "\n"
            << "arr ptr: " << &arr << "\n"
            << "arr[0]: " << &arr[0] << "\n";
    // Reusing the same storage with a new Item:
    ptr->~Item();
    new (&storage) Item{2};
    ptr = std::launder(ptr);
    int y = ptr->id; // OK: 2


    {
        // Source - https://stackoverflow.com/a/39382728
        // Posted by Nicol Bolas, modified by community. See post 'Timeline' for change history
        // Retrieved 2026-12-10, License - CC BY-SA 4.0

        struct X { const int n; };
        struct U { X x; };

        U u = {{ 1 }};
        X* old_ptr = &u.x;              // Bound to X{1}
        new (&u.x) X{5};                // Starts new X{5}
        std::cout << "NOT laundered old n: " << old_ptr->n << "\n"; // TRUE use of std::launder!
        std::cout << "laundered old n: " << std::launder(old_ptr)->n << "\n"; // TRUE use of std::launder!

    }
}
