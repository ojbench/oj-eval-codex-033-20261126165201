#include "src.hpp"
#include <cassert>
#include <list>
#include <random>
#include <type_traits>

struct Value {
    static int alive;
    static int copies_left;
    int value;
    explicit Value(int n) : value(n) { ++alive; }
    Value(const Value &other) : value(other.value) {
        if (copies_left == 0) throw 1;
        if (copies_left > 0) --copies_left;
        ++alive;
    }
    ~Value() { --alive; }
};
int Value::alive = 0;
int Value::copies_left = -1;

int main() {
    static_assert(!std::is_constructible<sjtu::list<int>::iterator,
                  sjtu::list<int>::const_iterator>::value, "const safety");
    std::mt19937 rng(2100);
    sjtu::list<int> actual;
    std::list<int> expected;
    for (int step = 0; step < 20000; ++step) {
        unsigned op = rng() % 6;
        int value = static_cast<int>(rng());
        if (op < 2) {
            if (op == 0) { actual.push_front(value); expected.push_front(value); }
            else { actual.push_back(value); expected.push_back(value); }
        } else if (op < 4 && !expected.empty()) {
            if (op == 2) { actual.pop_front(); expected.pop_front(); }
            else { actual.pop_back(); expected.pop_back(); }
        } else {
            std::size_t index = rng() % (expected.size() + 1);
            auto a = actual.begin();
            auto b = expected.begin();
            std::advance(a, index);
            std::advance(b, index);
            if (op == 4 || b == expected.end()) {
                assert(*actual.insert(a, value) == *expected.insert(b, value));
            } else {
                a = actual.erase(a);
                b = expected.erase(b);
                assert((a == actual.end()) == (b == expected.end()));
                if (b != expected.end()) assert(*a == *b);
            }
        }
        assert(actual.size() == expected.size());
        auto a = actual.cbegin();
        for (int v : expected) { assert(*a == v); a++; }
        assert(a == actual.end());
        assert(actual.begin() == actual.cbegin());
        auto r = actual.end();
        for (auto b = expected.rbegin(); b != expected.rend(); ++b) {
            assert(*--r == *b);
        }
        if (step % 100 == 0) {
            sjtu::list<int> copy(actual);
            copy = copy;
            actual = copy;
        }
    }
    {
        sjtu::list<Value> source;
        source.push_back(Value(1));
        source.push_back(Value(2));
        sjtu::list<Value> target;
        target.push_back(Value(3));
        Value::copies_left = 1;
        try { target = source; assert(false); } catch (int) {}
        assert(Value::alive == 3 && target.front().value == 3);
        Value::copies_left = -1;
        target = source;
        assert(target.begin()->value == 1);
        auto stable = target.begin();
        target.push_back(Value(4));
        assert(stable->value == 1);
    }
    assert(Value::alive == 0);
    actual.clear();
    assert(actual.begin() == actual.end() && actual.empty());
    try { actual.erase(actual.end()); assert(false); }
    catch (const std::invalid_argument &) {}
    sjtu::list<int> other;
    try { actual.insert(other.end(), 1); assert(false); }
    catch (const std::invalid_argument &) {}
}
