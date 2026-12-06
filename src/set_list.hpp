#ifndef SET_LIST_HPP
#define SET_LIST_HPP

#include <algorithm>
#include <functional>
#include <iterator>
#include <memory>
#include <ranges>
#include <concepts>
#include <cstddef>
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
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        explicit ListIterator(std::shared_ptr<ListNode> ptr = nullptr)
            : ptr{ptr}
        {
        }

        ListIterator& operator++()
        {
            if (ptr != nullptr) {
                ptr = ptr->next;
            }
            return *this;
        }

        ListIterator operator++(int)
        {
            ListIterator old = *this;
            ++(*this);
            return old;
        }

        T& operator*() const
        {
            return ptr->data;
        }

        T* operator->() const
        {
            return &(ptr->data);
        }

        bool operator==(const ListIterator& other) const = default;

    private:
        std::shared_ptr<ListNode> ptr;
    };

    using value_type = T;
    using iterator = ListIterator;

    static_assert(std::forward_iterator<iterator>);

    SetList() = default;

    template <std::ranges::input_range Rng>
    explicit SetList(Rng&& rng)
    {
        std::ranges::for_each(std::forward<Rng>(rng),
                              std::bind_front(&SetList::insert, this));
    }

    ListIterator begin()
    {
        return ListIterator{head};
    }

    ListIterator end()
    {
        return ListIterator{nullptr};
    }

    ListIterator find(const T& value)
    {
        for (auto curr = head; curr != nullptr; curr = curr->next) {
            if (curr->data == value) {
                return ListIterator{curr};
            }
        }

        return end();
    }

    bool contains(const T& value)
    {
        return find(value) != end();
    }

    ListIterator insert(T value)
    {
        auto found = find(value);

        if (found != end()) {
            return found;
        }

        head = std::make_shared<ListNode>(ListNode{std::move(value), head});
        return ListIterator{head};
    }

private:
    std::shared_ptr<ListNode> head = nullptr;
};

#endif