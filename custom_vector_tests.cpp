#include "custom_vector.hpp"

// =====================================================
// 1. DEFAULT CONSTRUCTION
// =====================================================

void test_default_constructor()
{
    CustomVector<int> vec;

    assert(vec.size() == 0);
    assert(vec.capacity() == 0);
    assert(vec.empty());
    assert(vec.data() == nullptr);
    assert(vec.begin() == vec.end());
}


// =====================================================
// 2. RESERVE
// =====================================================

void test_reserve()
{
    CustomVector<int> vec;

    vec.reserve(10);

    assert(vec.size() == 0);
    assert(vec.capacity() >= 10);
    assert(vec.empty());
    assert(vec.data() != nullptr);

    vec.push_back(10);
    vec.push_back(20);
    vec.push_back(30);

    int* original = vec.data();

    vec.reserve(5);

    assert(vec.data() == original);
    assert(vec.capacity() >= 10);
    assert(vec.size() == 3);

    vec.reserve(100);

    assert(vec.capacity() >= 100);
    assert(vec.size() == 3);

    assert(vec[0] == 10);
    assert(vec[1] == 20);
    assert(vec[2] == 30);
}


// =====================================================
// 3. PUSH_BACK AND AUTOMATIC GROWTH
// =====================================================

void test_push_back()
{
    CustomVector<int> vec;

    int x = 10;
    const int y = 20;

    vec.push_back(x);
    vec.push_back(y);
    vec.push_back(30);

    assert(vec.size() == 3);
    assert(vec[0] == 10);
    assert(vec[1] == 20);
    assert(vec[2] == 30);

    assert(x == 10);
    assert(y == 20);
}

void test_geometric_growth()
{
    CustomVector<int> vec;

    for (int i = 0; i < 10000; ++i)
    {
        vec.push_back(i);

        assert(vec.size() == static_cast<size_t>(i + 1));
        assert(vec.capacity() >= vec.size());
    }

    for (int i = 0; i < 10000; ++i)
    {
        assert(vec[i] == i);
    }

    assert(vec.capacity() == 16384);
}


// =====================================================
// 4. EMPLACE_BACK
// =====================================================

void test_emplace_back()
{
    struct Person
    {
        std::string name;
        int age;

        Person(std::string n, int a)
            : name(std::move(n)), age(a)
        {
        }
    };

    CustomVector<Person> vec;

    Person& first = vec.emplace_back("Hassan", 23);

    assert(first.name == "Hassan");
    assert(first.age == 23);
    assert(&first == &vec[0]);

    vec.emplace_back("Mohammed", 25);

    assert(vec.size() == 2);
    assert(vec[0].name == "Hassan");
    assert(vec[1].name == "Mohammed");
    assert(vec[1].age == 25);

    vec.reserve(10);

    Person& third = vec.emplace_back("Omar", 30);

    assert(&third == &vec[2]);
    assert(third.name == "Omar");
    assert(third.age == 30);
}


// =====================================================
// 5. ELEMENT ACCESS
// =====================================================

void test_element_access()
{
    CustomVector<int> vec;

    vec.push_back(10);
    vec.push_back(20);
    vec.push_back(30);

    assert(vec.front() == 10);
    assert(vec.back() == 30);
    assert(vec.at(1) == 20);

    vec[0] = 100;
    vec.at(1) = 200;
    vec.back() = 300;

    assert(vec[0] == 100);
    assert(vec[1] == 200);
    assert(vec[2] == 300);

    assert(vec.data()[0] == 100);
    assert(vec.data()[1] == 200);

    const auto& ref = vec;

    assert(ref.front() == 100);
    assert(ref.back() == 300);
    assert(ref.at(1) == 200);
    assert(ref[0] == 100);
}


// =====================================================
// 6. CONST CORRECTNESS
// =====================================================

void test_const_correctness()
{
    using V = CustomVector<int>;

    static_assert(std::is_same_v<
        decltype(std::declval<V&>().at(0)),
        int&
    >);

    static_assert(std::is_same_v<
        decltype(std::declval<const V&>().at(0)),
        const int&
    >);

    static_assert(std::is_same_v<
        decltype(std::declval<V&>()[0]),
        int&
    >);

    static_assert(std::is_same_v<
        decltype(std::declval<const V&>()[0]),
        const int&
    >);

    static_assert(std::is_same_v<
        decltype(std::declval<V&>().data()),
        int*
    >);

    static_assert(std::is_same_v<
        decltype(std::declval<const V&>().data()),
        const int*
    >);

    static_assert(std::is_same_v<
        decltype(std::declval<V&>().begin()),
        int*
    >);

    static_assert(std::is_same_v<
        decltype(std::declval<const V&>().begin()),
        const int*
    >);

    static_assert(std::is_same_v<
        decltype(std::declval<V&>().cbegin()),
        const int*
    >);

    static_assert(std::is_nothrow_move_constructible_v<V>);
    static_assert(std::is_nothrow_move_assignable_v<V>);

    static_assert(!std::is_nothrow_copy_constructible_v<V>);
    static_assert(!std::is_nothrow_copy_assignable_v<V>);
}


// =====================================================
// 7. BOUNDS CHECKING
// =====================================================

template<typename F>
void expect_out_of_range(F&& function)
{
    bool caught = false;

    try
    {
        function();
    }
    catch (const std::out_of_range&)
    {
        caught = true;
    }

    assert(caught);
}

void test_bounds_checking()
{
    CustomVector<int> vec;

    expect_out_of_range([&] { vec.at(0); });
    expect_out_of_range([&] { vec.front(); });
    expect_out_of_range([&] { vec.back(); });
    expect_out_of_range([&] { vec.pop_back(); });
    expect_out_of_range([&] { vec.replace(0, 10); });

    vec.push_back(10);

    expect_out_of_range([&] { vec.at(1); });
    expect_out_of_range([&] { vec.at(100); });

    assert(vec.at(0) == 10);
}


// =====================================================
// 8. POP_BACK
// =====================================================

void test_pop_back()
{
    CustomVector<int> vec;

    vec.reserve(10);
    vec.push_back(10);
    vec.push_back(20);
    vec.push_back(30);

    size_t original_capacity = vec.capacity();
    int* original_data = vec.data();

    vec.pop_back();

    assert(vec.size() == 2);
    assert(vec.back() == 20);

    vec.pop_back();

    assert(vec.size() == 1);
    assert(vec.back() == 10);

    vec.pop_back();

    assert(vec.empty());
    assert(vec.size() == 0);
    assert(vec.capacity() == original_capacity);
    assert(vec.data() == original_data);
}


// =====================================================
// 9. CLEAR
// =====================================================

void test_clear()
{
    CustomVector<std::string> vec;

    vec.reserve(20);
    vec.emplace_back("Hello");
    vec.emplace_back("World");

    size_t original_capacity = vec.capacity();
    auto* original_data = vec.data();

    vec.clear();

    assert(vec.empty());
    assert(vec.size() == 0);
    assert(vec.capacity() == original_capacity);
    assert(vec.data() == original_data);

    vec.clear();

    assert(vec.empty());

    vec.emplace_back("Reused");

    assert(vec.size() == 1);
    assert(vec[0] == "Reused");
    assert(vec.data() == original_data);
}


// =====================================================
// 10. REPLACE
// =====================================================

void test_replace()
{
    CustomVector<std::string> vec;

    vec.emplace_back("Hello");
    vec.emplace_back("World");

    size_t capacity = vec.capacity();
    auto* address = vec.data();

    vec.replace(0, 5, 'A');

    assert(vec[0] == "AAAAA");
    assert(vec[1] == "World");
    assert(vec.size() == 2);
    assert(vec.capacity() == capacity);
    assert(vec.data() == address);

    // Self-referencing replacement.
    vec.replace(0, vec[0]);

    assert(vec[0] == "AAAAA");
}


// =====================================================
// 11. SELF-REFERENCING INSERTION
// =====================================================

void test_aliasing()
{
    CustomVector<std::string> vec;

    vec.emplace_back("Hello");

    assert(vec.size() == vec.capacity());

    // Forces reallocation while the argument refers
    // to an element in the original allocation.
    vec.push_back(vec[0]);

    assert(vec.size() == 2);
    assert(vec[0] == "Hello");
    assert(vec[1] == "Hello");

    vec.emplace_back(vec[1]);

    assert(vec.size() == 3);
    assert(vec[2] == "Hello");

    // Insertion without reallocation.
    vec.reserve(20);
    vec.push_back(vec[0]);

    assert(vec.size() == 4);
    assert(vec[3] == "Hello");
}


// =====================================================
// 12. COPY CONSTRUCTOR
// =====================================================

void test_copy_constructor()
{
    CustomVector<std::string> original;

    original.reserve(10);
    original.emplace_back("Hello");
    original.emplace_back("World");

    const auto& ref = original;
    CustomVector<std::string> copy(ref);

    assert(copy.size() == original.size());
    assert(copy.capacity() == original.capacity());

    assert(copy[0] == original[0]);
    assert(copy[1] == original[1]);

    assert(copy.data() != original.data());

    copy[0] = "Modified";

    assert(original[0] == "Hello");
    assert(copy[0] == "Modified");

    copy.clear();

    assert(original.size() == 2);
    assert(copy.empty());

    // Copy an empty vector.
    CustomVector<int> empty;
    CustomVector<int> empty_copy(empty);

    assert(empty_copy.empty());

    // Copy a reserved but empty vector.
    empty.reserve(10);
    CustomVector<int> reserved_copy(empty);

    assert(reserved_copy.empty());
    assert(reserved_copy.capacity() == 10);
}


// =====================================================
// 13. COPY ASSIGNMENT
// =====================================================

void test_copy_assignment()
{
    CustomVector<int> source;

    source.push_back(10);
    source.push_back(20);
    source.push_back(30);

    // Assign to a smaller vector.
    CustomVector<int> smaller;
    smaller.push_back(100);

    smaller = source;

    assert(smaller.size() == 3);
    assert(smaller[0] == 10);
    assert(smaller[1] == 20);
    assert(smaller[2] == 30);
    assert(smaller.data() != source.data());

    // Assign to a larger vector.
    CustomVector<int> larger;

    for (int i = 0; i < 10; ++i)
        larger.push_back(i);

    larger = source;

    assert(larger.size() == 3);
    assert(larger[0] == 10);
    assert(larger[1] == 20);
    assert(larger[2] == 30);

    // Assign to an equally sized vector.
    CustomVector<int> equal;
    equal.push_back(1);
    equal.push_back(2);
    equal.push_back(3);

    equal = source;

    assert(equal.size() == 3);
    assert(equal[0] == 10);
    assert(equal[1] == 20);
    assert(equal[2] == 30);

    // Assign to an empty vector.
    CustomVector<int> empty;

    empty = source;

    assert(empty.size() == 3);
    assert(empty[2] == 30);

    // Assign from an empty vector.
    CustomVector<int> empty_source;

    empty = empty_source;

    assert(empty.empty());

    // Check independent ownership.
    smaller[0] = 999;

    assert(source[0] == 10);

    // Assignment from a const vector.
    const auto& const_source = source;

    smaller = const_source;

    assert(smaller[0] == 10);
}

void test_copy_assignment_storage_reuse()
{
    CustomVector<int> destination;
    destination.reserve(100);
    destination.push_back(999);

    CustomVector<int> source;
    source.push_back(10);
    source.push_back(20);
    source.push_back(30);

    int* original_address = destination.data();
    size_t original_capacity = destination.capacity();

    destination = source;

    assert(destination.data() == original_address);
    assert(destination.capacity() == original_capacity);

    assert(destination.size() == 3);
    assert(destination[0] == 10);
    assert(destination[1] == 20);
    assert(destination[2] == 30);
}

void test_self_copy_assignment()
{
    CustomVector<int> vec;

    vec.push_back(10);
    vec.push_back(20);

    int* address = vec.data();

    auto& self = vec;
    vec = self;

    assert(vec.size() == 2);
    assert(vec[0] == 10);
    assert(vec[1] == 20);
    assert(vec.data() == address);
}


// =====================================================
// 14. MOVE CONSTRUCTOR
// =====================================================

void test_move_constructor()
{
    CustomVector<int> source;

    source.reserve(10);
    source.push_back(10);
    source.push_back(20);

    int* original_address = source.data();

    CustomVector<int> destination(std::move(source));

    assert(destination.data() == original_address);
    assert(destination.size() == 2);
    assert(destination.capacity() == 10);

    assert(destination[0] == 10);
    assert(destination[1] == 20);

    assert(source.data() == nullptr);
    assert(source.size() == 0);
    assert(source.capacity() == 0);

    // Reuse the moved-from object.
    source.push_back(100);

    assert(source.size() == 1);
    assert(source[0] == 100);
    assert(destination[0] == 10);
}


// =====================================================
// 15. MOVE ASSIGNMENT
// =====================================================

void test_move_assignment()
{
    CustomVector<std::string> source;

    source.reserve(10);
    source.emplace_back("Hello");
    source.emplace_back("World");

    auto* original_address = source.data();

    CustomVector<std::string> destination;

    destination.emplace_back("Old");
    destination.emplace_back("Data");

    destination = std::move(source);

    assert(destination.data() == original_address);
    assert(destination.size() == 2);
    assert(destination.capacity() == 10);

    assert(destination[0] == "Hello");
    assert(destination[1] == "World");

    assert(source.empty());
    assert(source.data() == nullptr);
    assert(source.capacity() == 0);

    source.emplace_back("Reused");

    assert(source[0] == "Reused");
}

void test_self_move_assignment()
{
    CustomVector<int> vec;

    vec.push_back(10);
    vec.push_back(20);

    int* original_address = vec.data();

    auto& self = vec;
    vec = std::move(self);

    assert(vec.size() == 2);
    assert(vec[0] == 10);
    assert(vec[1] == 20);
    assert(vec.data() == original_address);
}


// =====================================================
// 16. ITERATORS
// =====================================================

void test_iterators()
{
    CustomVector<int> vec;

    vec.push_back(10);
    vec.push_back(20);
    vec.push_back(30);

    assert(vec.end() - vec.begin() == 3);

    int sum = 0;

    for (auto it = vec.begin(); it != vec.end(); ++it)
    {
        sum += *it;
    }

    assert(sum == 60);

    // Modify elements through iterators.
    for (int& item : vec)
    {
        item *= 2;
    }

    assert(vec[0] == 20);
    assert(vec[1] == 40);
    assert(vec[2] == 60);

    // Const iteration.
    const auto& ref = vec;

    sum = 0;

    for (auto it = ref.cbegin(); it != ref.cend(); ++it)
    {
        sum += *it;
    }

    assert(sum == 120);

    vec.clear();

    assert(vec.begin() == vec.end());
    assert(vec.cbegin() == vec.cend());
}


// =====================================================
// 17. STANDARD LIBRARY ALGORITHMS
// =====================================================

void test_standard_algorithms()
{
    CustomVector<int> vec;

    vec.push_back(50);
    vec.push_back(10);
    vec.push_back(40);
    vec.push_back(20);
    vec.push_back(30);

    std::sort(vec.begin(), vec.end());

    for (size_t i = 0; i < vec.size(); ++i)
    {
        assert(vec[i] == static_cast<int>((i + 1) * 10));
    }

    auto it = std::find(vec.begin(), vec.end(), 30);

    assert(it != vec.end());
    assert(*it == 30);

    it = std::find(vec.begin(), vec.end(), 999);

    assert(it == vec.end());

    std::reverse(vec.begin(), vec.end());

    assert(vec.front() == 50);
    assert(vec.back() == 10);
}


// =====================================================
// 18. MOVE-ONLY TYPES
// =====================================================

void test_move_only_types()
{
    CustomVector<std::unique_ptr<int>> vec;

    auto ptr = std::make_unique<int>(10);
    int* original_address = ptr.get();

    vec.push_back(std::move(ptr));

    assert(ptr == nullptr);
    assert(*vec[0] == 10);
    assert(vec[0].get() == original_address);

    vec.push_back(std::make_unique<int>(20));
    vec.push_back(std::make_unique<int>(30));

    vec.reserve(100);

    assert(vec.size() == 3);

    assert(*vec[0] == 10);
    assert(*vec[1] == 20);
    assert(*vec[2] == 30);

    assert(vec[0].get() == original_address);

    CustomVector<std::unique_ptr<int>> moved(std::move(vec));

    assert(vec.empty());
    assert(moved.size() == 3);
    assert(*moved[0] == 10);
}


// =====================================================
// 19. OBJECT LIFETIME TRACKER
// =====================================================

struct Tracked
{
    inline static int alive = 0;
    inline static int constructed = 0;
    inline static int destroyed = 0;
    inline static int copied = 0;
    inline static int moved = 0;

    int value;

    explicit Tracked(int v)
        : value(v)
    {
        ++alive;
        ++constructed;
    }

    Tracked(const Tracked& other)
        : value(other.value)
    {
        ++alive;
        ++constructed;
        ++copied;
    }

    Tracked(Tracked&& other) noexcept
        : value(other.value)
    {
        other.value = -1;

        ++alive;
        ++constructed;
        ++moved;
    }

    Tracked& operator=(const Tracked&) = default;
    Tracked& operator=(Tracked&&) noexcept = default;

    ~Tracked()
    {
        --alive;
        ++destroyed;
    }

    static void reset()
    {
        assert(alive == 0);

        constructed = 0;
        destroyed = 0;
        copied = 0;
        moved = 0;
    }
};

void test_object_lifetimes()
{
    Tracked::reset();

    {
        CustomVector<Tracked> vec;

        vec.reserve(100);

        // Reserving should not construct objects.
        assert(Tracked::alive == 0);
        assert(Tracked::constructed == 0);

        vec.emplace_back(10);
        vec.emplace_back(20);
        vec.emplace_back(30);

        assert(Tracked::alive == 3);

        vec.pop_back();

        assert(Tracked::alive == 2);

        vec.reserve(200);

        assert(Tracked::alive == 2);
        assert(Tracked::moved == 2);
        assert(Tracked::copied == 0);

        vec.clear();

        assert(Tracked::alive == 0);
        assert(vec.capacity() == 200);

        vec.emplace_back(100);

        assert(Tracked::alive == 1);
    }

    assert(Tracked::alive == 0);
    assert(Tracked::constructed == Tracked::destroyed);
}

void test_move_assignment_cleanup()
{
    Tracked::reset();

    {
        CustomVector<Tracked> source;
        source.emplace_back(10);
        source.emplace_back(20);

        CustomVector<Tracked> destination;
        destination.emplace_back(100);
        destination.emplace_back(200);
        destination.emplace_back(300);

        assert(Tracked::alive == 5);

        int destroyed_before = Tracked::destroyed;

        destination = std::move(source);

        // Destination's three old objects must be destroyed.
        assert(Tracked::destroyed == destroyed_before + 3);
        assert(Tracked::alive == 2);

        assert(source.empty());
        assert(destination.size() == 2);

        assert(destination[0].value == 10);
        assert(destination[1].value == 20);

        // Ownership transfer should not move individual elements.
    }

    assert(Tracked::alive == 0);
    assert(Tracked::constructed == Tracked::destroyed);
}

void test_copy_lifetimes()
{
    Tracked::reset();

    {
        CustomVector<Tracked> original;

        original.emplace_back(10);
        original.emplace_back(20);

        assert(Tracked::alive == 2);

        CustomVector<Tracked> copy(original);

        assert(Tracked::alive == 4);
        assert(copy.data() != original.data());

        copy[0].value = 999;

        assert(original[0].value == 10);

        copy.clear();

        assert(Tracked::alive == 2);
    }

    assert(Tracked::alive == 0);
    assert(Tracked::constructed == Tracked::destroyed);
}


// =====================================================
// 20. THROWING TEST TYPE
// =====================================================

struct Throwing
{
    inline static int alive = 0;
    inline static int copies_before_throw = -1;

    int value;

    explicit Throwing(int v)
        : value(v)
    {
        if (v == -999)
            throw std::runtime_error("Construction failed");

        ++alive;
    }

    Throwing(const Throwing& other)
        : value(other.value)
    {
        if (copies_before_throw == 0)
            throw std::runtime_error("Copy failed");

        if (copies_before_throw > 0)
            --copies_before_throw;

        ++alive;
    }

    // Potentially throwing move means reserve() should
    // prefer copying using std::move_if_noexcept.
    Throwing(Throwing&& other) noexcept(false)
        : value(other.value)
    {
        other.value = -1;
        ++alive;
    }

    Throwing& operator=(const Throwing&) = default;
    Throwing& operator=(Throwing&&) noexcept = default;

    ~Throwing()
    {
        --alive;
    }
};


// =====================================================
// 21. EXCEPTION SAFETY: RESERVE
// =====================================================

void test_reserve_exception()
{
    assert(Throwing::alive == 0);

    {
        CustomVector<Throwing> vec;

        vec.reserve(4);

        vec.emplace_back(10);
        vec.emplace_back(20);
        vec.emplace_back(30);

        auto* original_address = vec.data();
        size_t original_capacity = vec.capacity();

        // First copy succeeds. Second copy throws.
        Throwing::copies_before_throw = 1;

        bool caught = false;

        try
        {
            vec.reserve(100);
        }
        catch (const std::runtime_error&)
        {
            caught = true;
        }

        Throwing::copies_before_throw = -1;

        assert(caught);
        assert(Throwing::alive == 3);

        assert(vec.data() == original_address);
        assert(vec.capacity() == original_capacity);
        assert(vec.size() == 3);

        assert(vec[0].value == 10);
        assert(vec[1].value == 20);
        assert(vec[2].value == 30);
    }

    assert(Throwing::alive == 0);
}


// =====================================================
// 22. EXCEPTION SAFETY: EMPLACE WITHOUT GROWTH
// =====================================================

void test_emplace_exception_no_growth()
{
    assert(Throwing::alive == 0);

    {
        CustomVector<Throwing> vec;

        vec.reserve(10);
        vec.emplace_back(10);

        bool caught = false;

        try
        {
            vec.emplace_back(-999);
        }
        catch (const std::runtime_error&)
        {
            caught = true;
        }

        assert(caught);
        assert(vec.size() == 1);
        assert(vec.capacity() == 10);
        assert(vec[0].value == 10);
        assert(Throwing::alive == 1);

        // Verify the vector remains usable.
        vec.emplace_back(20);

        assert(vec.size() == 2);
        assert(Throwing::alive == 2);
    }

    assert(Throwing::alive == 0);
}


// =====================================================
// 23. EXCEPTION SAFETY: INCOMING CONSTRUCTION DURING GROWTH
// =====================================================

void test_emplace_exception_with_growth()
{
    assert(Throwing::alive == 0);

    {
        CustomVector<Throwing> vec;

        vec.emplace_back(10);

        assert(vec.size() == vec.capacity());

        auto* original_address = vec.data();

        bool caught = false;

        try
        {
            vec.emplace_back(-999);
        }
        catch (const std::runtime_error&)
        {
            caught = true;
        }

        assert(caught);
        assert(vec.size() == 1);
        assert(vec.capacity() == 1);
        assert(vec.data() == original_address);
        assert(vec[0].value == 10);
        assert(Throwing::alive == 1);
    }

    assert(Throwing::alive == 0);
}


// =====================================================
// 24. EXCEPTION SAFETY: TRANSFER DURING GROWTH
// =====================================================

void test_growth_transfer_exception()
{
    assert(Throwing::alive == 0);

    {
        CustomVector<Throwing> vec;

        vec.reserve(2);
        vec.emplace_back(10);
        vec.emplace_back(20);

        auto* original_address = vec.data();

        // New incoming element is constructed successfully.
        // First existing element is copied successfully.
        // Second existing element throws during copying.
        Throwing::copies_before_throw = 1;

        bool caught = false;

        try
        {
            vec.emplace_back(30);
        }
        catch (const std::runtime_error&)
        {
            caught = true;
        }

        Throwing::copies_before_throw = -1;

        assert(caught);

        // Incoming and partially transferred elements
        // must both have been destroyed.
        assert(Throwing::alive == 2);

        assert(vec.size() == 2);
        assert(vec.capacity() == 2);
        assert(vec.data() == original_address);

        assert(vec[0].value == 10);
        assert(vec[1].value == 20);
    }

    assert(Throwing::alive == 0);
}


// =====================================================
// 25. EXCEPTION SAFETY: COPY CONSTRUCTOR
// =====================================================

void test_copy_constructor_exception()
{
    assert(Throwing::alive == 0);

    {
        CustomVector<Throwing> source;

        source.reserve(3);
        source.emplace_back(10);
        source.emplace_back(20);
        source.emplace_back(30);

        Throwing::copies_before_throw = 1;

        bool caught = false;

        try
        {
            CustomVector<Throwing> copy(source);
        }
        catch (const std::runtime_error&)
        {
            caught = true;
        }

        Throwing::copies_before_throw = -1;

        assert(caught);

        // Only the original three objects should remain.
        assert(Throwing::alive == 3);

        assert(source.size() == 3);
        assert(source[0].value == 10);
        assert(source[1].value == 20);
        assert(source[2].value == 30);
    }

    assert(Throwing::alive == 0);
}


// =====================================================
// 26. EXCEPTION SAFETY: COPY ASSIGNMENT
// =====================================================

void test_copy_assignment_exception()
{
    assert(Throwing::alive == 0);

    {
        CustomVector<Throwing> source;
        source.reserve(3);

        source.emplace_back(10);
        source.emplace_back(20);
        source.emplace_back(30);

        CustomVector<Throwing> destination;
        destination.reserve(10);

        destination.emplace_back(100);
        destination.emplace_back(200);

        Throwing::copies_before_throw = 1;

        bool caught = false;

        try
        {
            destination = source;
        }
        catch (const std::runtime_error&)
        {
            caught = true;
        }

        Throwing::copies_before_throw = -1;

        assert(caught);

        // Your copy assignment provides the basic guarantee.
        // Some elements may have changed, but the destination
        // must remain valid and free of resource leaks.
        assert(destination.size() == 2);
        assert(destination.capacity() == 10);
        assert(Throwing::alive == 5);

        // The source must remain unchanged.
        assert(source[0].value == 10);
        assert(source[1].value == 20);
        assert(source[2].value == 30);

        // Verify the destination remains usable.
        destination.clear();
        destination.emplace_back(500);

        assert(destination.size() == 1);
        assert(destination[0].value == 500);
    }

    assert(Throwing::alive == 0);
}

void test_capacity_overflow()
{
    CustomVector<int> vec;

    vec.push_back(10);

    bool caught = false;

    try
    {
        vec.reserve(vec.max_size() + 1);
    }
    catch (const std::length_error&)
    {
        caught = true;
    }

    assert(caught);
    assert(vec.size() == 1);
    assert(vec[0] == 10);
}


// =====================================================
// TEST RUNNER
// =====================================================

#define RUN_TEST(test)                      \
    do                                      \
    {                                       \
        test();                             \
        std::cout << "[PASS] "              \
                  << #test << '\n';         \
    } while (false)

int main()
{
    RUN_TEST(test_default_constructor);

    RUN_TEST(test_reserve);

    RUN_TEST(test_push_back);
    RUN_TEST(test_geometric_growth);

    RUN_TEST(test_emplace_back);

    RUN_TEST(test_element_access);
    RUN_TEST(test_const_correctness);
    RUN_TEST(test_bounds_checking);

    RUN_TEST(test_pop_back);
    RUN_TEST(test_clear);
    RUN_TEST(test_replace);

    RUN_TEST(test_aliasing);

    RUN_TEST(test_copy_constructor);
    RUN_TEST(test_copy_assignment);
    RUN_TEST(test_copy_assignment_storage_reuse);
    RUN_TEST(test_self_copy_assignment);

    RUN_TEST(test_move_constructor);
    RUN_TEST(test_move_assignment);
    RUN_TEST(test_self_move_assignment);

    RUN_TEST(test_iterators);
    RUN_TEST(test_standard_algorithms);
    RUN_TEST(test_move_only_types);

    RUN_TEST(test_object_lifetimes);
    RUN_TEST(test_move_assignment_cleanup);
    RUN_TEST(test_copy_lifetimes);

    RUN_TEST(test_reserve_exception);
    RUN_TEST(test_emplace_exception_no_growth);
    RUN_TEST(test_emplace_exception_with_growth);
    RUN_TEST(test_growth_transfer_exception);
    RUN_TEST(test_copy_constructor_exception);
    RUN_TEST(test_copy_assignment_exception);

    RUN_TEST(test_capacity_overflow);

    std::cout << "\nAll CustomVector tests passed!\n";

    return 0;
}