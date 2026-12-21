#include <iostream>
#include <stdexcept>
#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_session.hpp>

struct ListNode
{
public:
    ListNode(int value, ListNode* prev = nullptr, ListNode* next = nullptr)
        : value(value), prev(prev), next(next)
    {
        if (prev != nullptr) prev->next = this;
        if (next != nullptr) next->prev = this;
    }

public:
    int value;
    ListNode* prev;
    ListNode* next;
};


class List
{
public:
    List()
        : m_head(new ListNode(static_cast<int>(0))), m_size(0),
        m_tail(new ListNode(0, m_head))
    {
    }

    List(const List&) = delete;
    List& operator=(const List&) = delete;

    virtual ~List()
    {
        Clear();
        delete m_head;
        delete m_tail;
    }

    bool Empty() { return m_size == 0; }

    unsigned long Size() { return m_size; }

    void PushFront(int value)
    {
        new ListNode(value, m_head, m_head->next);
        ++m_size;
    }

    void PushBack(int value)
    {
        new ListNode(value, m_tail->prev, m_tail);
        ++m_size;
    }

    int PopFront()
    {
        if (Empty()) throw std::runtime_error("list is empty");
        auto node = extractPrev(m_head->next->next);
        int ret = node->value;
        delete node;
        return ret;
    }

    int PopBack()
    {
        if (Empty()) throw std::runtime_error("list is empty");
        auto node = extractPrev(m_tail);
        int ret = node->value;
        delete node;
        return ret;
    }

    void Clear()
    {
        auto current = m_head->next;
        while (current != m_tail)
        {
            current = current->next;
            delete extractPrev(current);
        }
    }

private:
    ListNode* extractPrev(ListNode* node)
    {
        auto target = node->prev;
        target->prev->next = target->next;
        target->next->prev = target->prev;
        --m_size;
        return target;
    }

private:
    ListNode* m_head;
    ListNode* m_tail;
    unsigned long m_size;
};


//test for method PushBack()

TEST_CASE("method_PushBack", "[List][method][PushBack]")
{
    List list1{};

    SECTION("Inserts into an empty list")
    {
        list1.PushBack(1);
        
        REQUIRE(list1.Size() == 1);
        CHECK(list1.PopBack() == 1);
    }

    SECTION("Inserts multiple elements at the back")
    {
        list1.PushBack(1);
        REQUIRE(list1.Size() == 1);

        list1.PushBack(2);
        REQUIRE(list1.Size() == 2);

        CHECK(list1.PopFront() == 1);
        CHECK(list1.PopFront() == 2);
    }

    SECTION("Inserts after clearing the list")
    {
        list1.PushBack(1);
        CHECK(list1.Size() == 1);

        list1.PushBack(2);
        CHECK(list1.Size() == 2);

        list1.PushBack(3);
        CHECK(list1.Size() == 3);

        list1.Clear();
        REQUIRE(list1.Size() == 0);

        list1.PushBack(99);
        REQUIRE(list1.Size() == 1);
        CHECK(list1.PopFront() == 99);
    }

    SECTION("Inserts after removing elements")
    {
        list1.PushBack(1);
        list1.PushBack(2);

        CHECK(list1.PopFront() == 1);

        list1.PushBack(3);
        REQUIRE(list1.Size() == 2);

        CHECK(list1.PopBack() == 3);
        CHECK(list1.PopBack() == 2);

        REQUIRE(list1.Size() == 0);

        list1.PushBack(1);
        REQUIRE(list1.Size() == 1);

        CHECK(list1.PopBack() == 1);
    }
}

//test for method PushFront()

TEST_CASE("method_PushFront", "[List][method][PushFront]")
{
    List list1{};

    SECTION("Inserts into an empty list")
    {
        list1.PushFront(1);

        REQUIRE(list1.Size() == 1);
        CHECK(list1.PopBack() == 1);
    }

    SECTION("Inserts multiple elements at the front")
    {
        list1.PushFront(1);
        REQUIRE(list1.Size() == 1);

        list1.PushFront(2);
        REQUIRE(list1.Size() == 2);

        CHECK(list1.PopFront() == 2);
        CHECK(list1.PopFront() == 1);
    }

    SECTION("Inserts after clearing the list")
    {
        list1.PushFront(1);
        CHECK(list1.Size() == 1);

        list1.PushFront(2);
        CHECK(list1.Size() == 2);

        list1.PushFront(3);
        CHECK(list1.Size() == 3);

        list1.Clear();
        REQUIRE(list1.Size() == 0);

        list1.PushFront(99);
        REQUIRE(list1.Size() == 1);
        CHECK(list1.PopFront() == 99);
    }

    SECTION("Inserts after removing elements")
    {
        list1.PushFront(1);
        list1.PushFront(2);

        CHECK(list1.PopFront() == 2);

        list1.PushFront(3);
        REQUIRE(list1.Size() == 2);

        CHECK(list1.PopBack() == 1);
        CHECK(list1.PopBack() == 3);

        REQUIRE(list1.Size() == 0);

        list1.PushFront(99);
        REQUIRE(list1.Size() == 1);

        CHECK(list1.PopBack() == 99);
    }
}

//test for method PopBack()

TEST_CASE("method_PopBack", "[List][method][PopBack]")
{
    List list1{};

    SECTION("Removes the only element")
    {
        list1.PushFront(88);
        
        REQUIRE(list1.Size() == 1);
        CHECK(list1.PopBack() == 88);

        CHECK(list1.Size() == 0);
    }

    SECTION("Removes elements from the back")
    {
        list1.PushFront(1);
        list1.PushFront(2);
        list1.PushFront(3);
        REQUIRE(list1.Size() == 3);

        CHECK(list1.PopBack() == 1);
        REQUIRE(list1.Size() == 2);

        CHECK(list1.PopBack() == 2);
        REQUIRE(list1.Size() == 1);

        CHECK(list1.PopBack() == 3);
        CHECK(list1.Size() == 0);
    }

    SECTION("Throws on an empty list and remains usable")
    {
        CHECK_THROWS_AS(list1.PopBack(), std::runtime_error);
        REQUIRE(list1.Size() == 0);

        list1.PushBack(1);
        REQUIRE(list1.Size() == 1);

        list1.PushBack(2);
        REQUIRE(list1.Size() == 2);
        
        list1.PushBack(3);
        REQUIRE(list1.Size() == 3);

        CHECK(list1.PopBack() == 3);
        CHECK(list1.Size() == 2);
    }
}

//test for method PopFront()

TEST_CASE("method_PopFront", "[List][method][PopFront]")
{
    List list1{};

    SECTION("Removes the only element")
    {
        list1.PushFront(88);

        REQUIRE(list1.Size() == 1);
        CHECK(list1.PopFront() == 88);

        CHECK(list1.Size() == 0);
    }

    SECTION("Removes elements from the front")
    {
        list1.PushFront(1);
        list1.PushFront(2);
        list1.PushFront(3);
        REQUIRE(list1.Size() == 3);

        CHECK(list1.PopFront() == 3);
        REQUIRE(list1.Size() == 2);

        CHECK(list1.PopFront() == 2);
        REQUIRE(list1.Size() == 1);

        CHECK(list1.PopFront() == 1);
        CHECK(list1.Size() == 0);
    }

    SECTION("Throws on an empty list and remains usable")
    {
        CHECK_THROWS_AS(list1.PopFront(), std::runtime_error);
        REQUIRE(list1.Size() == 0);

        list1.PushBack(1);
        REQUIRE(list1.Size() == 1);

        list1.PushBack(2);
        REQUIRE(list1.Size() == 2);

        list1.PushBack(3);
        REQUIRE(list1.Size() == 3);

        CHECK(list1.PopFront() == 1);
        CHECK(list1.Size() == 2);
    }
}

//comprehensive test

TEST_CASE("comprehensive_test", "[List][complex]")
{
    List list1{};

    list1.PushFront(1);
    list1.PushFront(2);
    list1.PushFront(3);

    REQUIRE(list1.Size() == 3);
    CHECK(list1.PopBack() == 1);

    REQUIRE(list1.Size() == 2);
    CHECK(list1.PopFront() == 3);

    REQUIRE(list1.Size() == 1);

    list1.PushBack(88);

    REQUIRE(list1.Size() == 2);
    CHECK(list1.PopBack() == 88);

    REQUIRE(list1.Size() == 1);
    CHECK(list1.PopFront() == 2);

    REQUIRE(list1.Size() == 0);
    CHECK_THROWS_AS(list1.PopBack(), std::runtime_error);
    CHECK_THROWS_AS(list1.PopFront(), std::runtime_error);
    REQUIRE(list1.Size() == 0);

    list1.PushBack(77);
    REQUIRE(list1.Size() == 1);
    CHECK(list1.PopBack() == 77);

    REQUIRE(list1.Size() == 0);

    list1.PushFront(100);
    REQUIRE(list1.Size() == 1);
    CHECK(list1.PopFront() == 100);
    CHECK(list1.Size() == 0);

}

int main(int argc, char* argv[])
{
    return Catch::Session().run(argc, argv);
}