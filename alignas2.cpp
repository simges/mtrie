#include <cstddef>
#include <new>
#include <iostream>

struct alignas(32) SimdBlock {
    float values[8];
};
struct Item {
    int x;
};
alignas(Item) std::byte storage[sizeof(Item)];

alignas(SimdBlock) std::byte raw_storage[sizeof(SimdBlock)];

struct mystruct {
    std::byte raw_storage2[32];
} a, b, c;

int main() {
    auto* block = new (raw_storage) SimdBlock{};
    static_assert(alignof(SimdBlock) == 32);
    std::cout << "Alignment of SimdBlock: " << alignof(SimdBlock) << "\n"
                << "size of SimdBlock: " << sizeof(SimdBlock) << "\n"
                << "alignment of raw_storage: " << alignof(raw_storage) << "\n"
                << "alignment of raw_storage2: " << alignof(mystruct::raw_storage2) << "\n"
                << "alignment of mystruct: " << alignof(mystruct) << "\n"
                << "size of mystruct: " << sizeof(mystruct) << "\n"
                << "alignment of a: " << alignof(a) << "\n"
                << "alignment of b: " << alignof(b) << "\n"
                << "alignment of c: " << alignof(c) << "\n"
                << "size of a: " << sizeof(a) << "\n"
                << "size of b: " << sizeof(b) << "\n"
                << "size of c: " << sizeof(c) << "\n"
                << "alignment of storage: " << alignof(storage) << "\n"
                << "size of storage: " << sizeof(storage) << "\n";
    new (&storage) Item{1};
    std::cout << "item->x: " << reinterpret_cast<Item*>(&storage[0])->x << "\n";
    reinterpret_cast<Item*>(&storage)->~Item();
    block->~SimdBlock();
}
