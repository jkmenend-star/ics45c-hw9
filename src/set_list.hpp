#ifndef SET_LIST_HPP
#define SET_LIST_HPP

#include <iterator>
#include <memory>
#include <utility>

template <typename T>
class SetList {
    struct ListNode {
        T data;
        std::shared_ptr<ListNode> next;
    };

public:
    class ListIterator {
    public:
        // iterator traits
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        explicit ListIterator(std::shared_ptr<ListNode> ptr = nullptr) : ptr{std::move(ptr)} {}

        // pre-increment
        ListIterator& operator++() {
            ptr = ptr->next;
            return *this;
        }

        // post-increment
        ListIterator operator++(int) {
            ListIterator old = *this;
            ptr = ptr->next;
            return old;
        }

        T& operator*() const { return ptr->data; }
        T* operator->() const { return &ptr->data; }

        bool operator==(const ListIterator& other) const = default;

    private:
        std::shared_ptr<ListNode> ptr;
    };

    // container traits
    using value_type = T;
    using iterator = ListIterator;

    static_assert(std::forward_iterator<iterator>);

    SetList() = default;

    ListIterator begin() { return ListIterator{head}; }
    ListIterator end() { return ListIterator{}; }

private:
    std::shared_ptr<ListNode> head = nullptr;
};

#endif

