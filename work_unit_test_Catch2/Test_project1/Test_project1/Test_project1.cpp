#include <iostream>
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


//test for method Empty()

TEST_CASE("method_Empty", "[List][method][Empty]")
{
    List list1{};

    SECTION("Newly created list")
    {
        CHECK(list1.Empty());
    }

    SECTION("After adding one element")
    {
        list1.PushFront(1);

        CHECK_FALSE(list1.Empty());
    }

    SECTION("After adding several elements")
    {
        list1.PushFront(1);
        list1.PushFront(2);
        list1.PushFront(3);
        list1.PushFront(4);

        CHECK_FALSE(list1.Empty());
    }

    SECTION("After removing the only element")
    {
        list1.PushFront(1);
        list1.PopFront();

        CHECK(list1.Empty());
    }

    SECTION("After calling Clear()")
    {
        list1.PushFront(1);
        list1.Clear();

        CHECK(list1.Empty());
    }
}

//test for method Size()

TEST_CASE("method_Size", "[List][method][Size]")
{
    List list1{};

    SECTION("Newly created list")
    {
        CHECK(list1.Size() == 0);
    }

    SECTION("After calling PushFront()")
    {
        list1.PushFront(1);
        CHECK(list1.Size() == 1);

        list1.PushFront(2);
        CHECK(list1.Size() == 2);
    }

    SECTION("After calling PopFront()")
    {
        list1.PushFront(1);
        list1.PushFront(2);

        list1.PopFront();
        CHECK(list1.Size() == 1);

        list1.PopFront();
        CHECK(list1.Size() == 0);

    }

    SECTION("After calling PushBack()")
    {
        list1.PushBack(1);
        CHECK(list1.Size() == 1);

        list1.PushBack(2);
        CHECK(list1.Size() == 2);
    }

    SECTION("After calling PopBack()")
    {
        list1.PushFront(1);
        list1.PushFront(2);

        list1.PopBack();
        CHECK(list1.Size() == 1);

        list1.PopBack();
        CHECK(list1.Size() == 0);
    }

    SECTION("After calling Clear()")
    {
        list1.PushFront(1);
        list1.PushFront(2);

        list1.Clear();

        CHECK(list1.Size() == 0);
    }


}

//test for method Clear()

TEST_CASE("method_Clear", "[List][method][Clear]")
{
    List list1{};

    SECTION("Clearing an empty list")
    {
        list1.Clear();
        CHECK(list1.Size() == 0);
    }

    SECTION("Clearing one element")
    {
        list1.PushFront(1);

        list1.Clear();
        CHECK(list1.Size() == 0);
    }

    SECTION("Clearing several elements")
    {
        list1.PushFront(1);
        list1.PushBack(2);

        list1.Clear();
        CHECK(list1.Size() == 0);
    }

    SECTION("Addition after cleaning")
    {
        list1.PushFront(1);
        list1.PushBack(2);

        list1.Clear();
        CHECK(list1.Size() == 0);

        list1.PushBack(99);

        CHECK(list1.Size() == 1);
    }

    SECTION("Removal after cleaning")
    {
        list1.PushFront(1);
        list1.PushBack(2);

        list1.Clear();
        CHECK(list1.Size() == 0);

        list1.PushBack(99);
        REQUIRE(list1.Size() == 1);

        CHECK(list1.PopFront() == 99);
        CHECK(list1.Size() == 0);
    }

    SECTION("Repeated clearing")
    {
        list1.PushFront(1);
        list1.PushBack(2);

        list1.Clear();
        REQUIRE(list1.Size() == 0);

        list1.Clear();
        CHECK(list1.Size() == 0);
    }

}

int main(int argc, char* argv[])
{
    return Catch::Session().run(argc, argv);
}