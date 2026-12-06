#ifndef MAP_ARRAY_HPP
#define MAP_ARRAY_HPP

#include <iterator>
#include <utility>
#include <vector>

template <typename Key, typename Value>
class MapArray {
public:
    class ArrayIterator {
    public:
        using iterator_category = std::random_access_iterator_tag;
        using value_type = std::pair<Key, Value>;
        using difference_type = std::ptrdiff_t;
        using pointer = value_type*;
        using reference = value_type&;

        explicit ArrayIterator(std::pair<Key, Value>* ptr = nullptr) : ptr{ptr} {}

        ArrayIterator& operator++() {
            ++ptr;
            return *this;
        }

        ArrayIterator& operator--() {
            --ptr;
            return *this;
        }

        ArrayIterator operator++(int) {
            ArrayIterator old = *this;
            ++ptr;
            return old;
        }

        ArrayIterator operator--(int) {
            ArrayIterator old = *this;
            --ptr;
            return old;
        }

        auto operator<=>(const ArrayIterator& other) const = default;

        std::pair<Key, Value>& operator*() const { return *ptr; }
        std::pair<Key, Value>* operator->() const { return ptr; }

    private:
        std::pair<Key, Value>* ptr;
    };

    using value_type = std::pair<Key, Value>;
    using iterator = ArrayIterator;

    static_assert(std::bidirectional_iterator<iterator>);

    ArrayIterator begin() { return ArrayIterator{data.data()}; }
    ArrayIterator end() { return ArrayIterator{data.data() + data.size()}; }

private:
    std::vector<std::pair<Key, Value>> data;
};

#endif

