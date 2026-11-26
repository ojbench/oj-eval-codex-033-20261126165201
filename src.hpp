#ifndef SJTU_LIST_HPP
#define SJTU_LIST_HPP

#include <cstddef>
#include <iterator>
#include <memory>
#include <stdexcept>
#include <type_traits>

namespace sjtu {

template <typename T> class list {
    // The sentinel contains only links, so an empty list never constructs T.
    struct link {
        link *prev;
        link *next;
        link() noexcept : prev(this), next(this) {}
    };
    struct node : link {
        T value;
        explicit node(const T &value) : value(value) {}
    };

    link root_;
    std::size_t size_ = 0;

    void adopt(list &other) noexcept {
        if (other.empty()) return;
        root_.next = other.root_.next;
        root_.prev = other.root_.prev;
        root_.next->prev = &root_;
        root_.prev->next = &root_;
        size_ = other.size_;
        other.root_.next = other.root_.prev = &other.root_;
        other.size_ = 0;
    }

public:
    template <bool Const> class basic_iterator {
        friend class list;
        template <bool> friend class basic_iterator;
        link *ptr_ = nullptr;
        const link *root_ = nullptr;

        basic_iterator(link *ptr, const link *root) noexcept
            : ptr_(ptr), root_(root) {}

    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = typename std::conditional<Const, const T *, T *>::type;
        using reference = typename std::conditional<Const, const T &, T &>::type;

        basic_iterator() noexcept = default;
        template <bool C, typename std::enable_if<Const && !C, int>::type = 0>
        basic_iterator(const basic_iterator<C> &other) noexcept
            : ptr_(other.ptr_), root_(other.root_) {}

        reference operator*() const {
            if (!ptr_ || ptr_ == root_) throw std::out_of_range("invalid list iterator");
            return static_cast<node *>(ptr_)->value;
        }
        pointer operator->() const { return std::addressof(operator*()); }
        basic_iterator &operator++() {
            if (!ptr_ || ptr_ == root_) throw std::out_of_range("increment past end");
            ptr_ = ptr_->next;
            return *this;
        }
        basic_iterator operator++(int) {
            basic_iterator old = *this;
            ++*this;
            return old;
        }
        basic_iterator &operator--() {
            if (!ptr_ || ptr_->prev == root_) throw std::out_of_range("decrement past begin");
            ptr_ = ptr_->prev;
            return *this;
        }
        basic_iterator operator--(int) {
            basic_iterator old = *this;
            --*this;
            return old;
        }
        template <bool C>
        bool operator==(const basic_iterator<C> &other) const noexcept {
            return ptr_ == other.ptr_;
        }
        template <bool C>
        bool operator!=(const basic_iterator<C> &other) const noexcept {
            return !(*this == other);
        }
    };

    using iterator = basic_iterator<false>;
    using const_iterator = basic_iterator<true>;

    list() noexcept = default;
    list(const list &other) : list() {
        try {
            for (const T &value : other) push_back(value);
        } catch (...) {
            clear();
            throw;
        }
    }
    list &operator=(const list &other) {
        if (this != &other) {
            list copy(other);
            clear();
            adopt(copy);
        }
        return *this;
    }
    ~list() { clear(); }

    T &front() {
        if (empty()) throw std::out_of_range("empty list");
        return static_cast<node *>(root_.next)->value;
    }
    const T &front() const {
        if (empty()) throw std::out_of_range("empty list");
        return static_cast<const node *>(root_.next)->value;
    }
    T &back() {
        if (empty()) throw std::out_of_range("empty list");
        return static_cast<node *>(root_.prev)->value;
    }
    const T &back() const {
        if (empty()) throw std::out_of_range("empty list");
        return static_cast<const node *>(root_.prev)->value;
    }
    iterator begin() noexcept { return iterator(root_.next, &root_); }
    iterator end() noexcept { return iterator(&root_, &root_); }
    const_iterator begin() const noexcept { return cbegin(); }
    const_iterator end() const noexcept { return cend(); }
    const_iterator cbegin() const noexcept { return const_iterator(root_.next, &root_); }
    const_iterator cend() const noexcept {
        return const_iterator(const_cast<link *>(&root_), &root_);
    }
    bool empty() const noexcept { return size_ == 0; }
    std::size_t size() const noexcept { return size_; }

    void clear() noexcept {
        link *current = root_.next;
        while (current != &root_) {
            link *next = current->next;
            delete static_cast<node *>(current);
            current = next;
        }
        root_.next = root_.prev = &root_;
        size_ = 0;
    }
    iterator insert(iterator pos, const T &value) {
        if (!pos.ptr_ || pos.root_ != &root_)
            throw std::invalid_argument("foreign list iterator");
        node *fresh = new node(value);
        fresh->prev = pos.ptr_->prev;
        fresh->next = pos.ptr_;
        fresh->prev->next = fresh;
        fresh->next->prev = fresh;
        ++size_;
        return iterator(fresh, &root_);
    }
    iterator erase(iterator pos) {
        if (!pos.ptr_ || pos.root_ != &root_ || pos.ptr_ == &root_)
            throw std::invalid_argument("invalid erase iterator");
        link *next = pos.ptr_->next;
        pos.ptr_->prev->next = next;
        next->prev = pos.ptr_->prev;
        delete static_cast<node *>(pos.ptr_);
        --size_;
        return iterator(next, &root_);
    }
    void push_front(const T &value) { insert(begin(), value); }
    void push_back(const T &value) { insert(end(), value); }
    void pop_front() { erase(begin()); }
    void pop_back() {
        if (empty()) throw std::out_of_range("empty list");
        erase(iterator(root_.prev, &root_));
    }
};

} // namespace sjtu

#endif
