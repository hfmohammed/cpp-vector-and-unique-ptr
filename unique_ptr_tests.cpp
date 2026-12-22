#include "unique_ptr.hpp"

void test_value_init_and_assignment() 
{
    UniquePtr<int> empty;
    assert(empty.get() == nullptr && "Fail: Data not initialized to nullptr");

    UniquePtr<int> number(5);
    assert(*number == 5 && "Invalid value for direct init");

    UniquePtr<std::string> str("Hello");
    assert(*str == "Hello" && "Invalid value for explicit init");

    UniquePtr<int> second(new int{9});
    assert(*second == 9 && "Invalid value for explicit init");

    int* temp = new int{1};
    UniquePtr<int> third(temp);
    assert(*third == 1 && "Invalid value for pointer init");

    int* number_adrr = number.get();
    UniquePtr<int> new_owner(std::move(number));
    assert(number.get() == nullptr && "Init by move failed");
    assert(new_owner.get() == number_adrr && "Init by move failed");
    assert(*new_owner == 5 && "Init by move failed");
    
    static_assert(!std::is_constructible_v<UniquePtr<std::string>, UniquePtr<std::string>&>, "FAIL: Init by assignment should fail");
    static_assert(std::is_constructible_v<UniquePtr<std::string>, UniquePtr<std::string>&&>, "FAIL: Init by move should pass");

    empty = new_owner.release();
    assert(*empty == 5 && "FAIL: release failed");
    assert(new_owner.get() == nullptr && "FAIL: release failed");

    empty = 0;
    assert(*empty == 0 && "FAIL: reassign failed");

    static_assert(!std::is_assignable_v<UniquePtr<int>&, UniquePtr<int>&>, "FAIL: couldnt assign"); // empty = second;

    empty = std::move(second);
    assert(second.get() == nullptr && "move must empty the source");
    assert(*empty == 9 && "FAIL: reassign failed");
}

void test_move_assignment_cleanup()
{
    struct Tracked {
        int& destructor_count;

        ~Tracked() {
            ++destructor_count;
        }
    };

    int old_destroyed = 0;
    int incoming_destroyed = 0;
    
    {
        UniquePtr<Tracked> destination{new Tracked{old_destroyed}};
        UniquePtr<Tracked> source{new Tracked{incoming_destroyed}};
        
        Tracked* original_addr = source.get();

        destination = std::move(source);

        assert(old_destroyed == 1 && "Move assignment must destroy old object");
        assert(incoming_destroyed == 0 && "Transfer object must stay alive");
        assert(source.get() == nullptr && "Source must be empty");
        assert(destination.get() == original_addr && "Address must be preserved");
    }

    assert(incoming_destroyed == 1 && "The transferred object must be destroyed due to the end of its lifetime");
}

int main() {
    test_value_init_and_assignment();
    test_move_assignment_cleanup();

    return 0;
}