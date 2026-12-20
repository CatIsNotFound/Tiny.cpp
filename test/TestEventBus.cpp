
/*************************************************************************************
 * MIT License                                                                       *
 *                                                                                   *
 * Copyright (c) 2026 CatIsNotFound                                                  *
 *                                                                                   *
 * Permission is hereby granted, free of charge, to any person obtaining a copy      *
 * of this software and associated documentation files (the "Software"), to deal     *
 * in the Software without restriction, including without limitation the rights      *
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell         *
 * copies of the Software, and to permit persons to whom the Software is             *
 * furnished to do so, subject to the following conditions:                          *
 *                                                                                   *
 * The above copyright notice and this permission notice shall be included in all    *
 * copies or substantial portions of the Software.                                   *
 *                                                                                   *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR        *
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,          *
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE       *
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER            *
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,     *
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE     *
 * SOFTWARE.                                                                         *
 *                                                                                   *
 *************************************************************************************/

#include <gtest/gtest.h>
#include "../src/Events/Events.hpp"

using namespace Tiny;
using namespace EV;

// ============================================================================
// EventBus singleton event bus tests
// ============================================================================

// Simple event types inheriting AbstractEvent for type-based dispatch.
struct EBSimpleEvent : public AbstractEvent {
    int value;
    explicit EBSimpleEvent(int v) : AbstractEvent(typeid(EBSimpleEvent)), value(v) {}
};
struct EBNameEvent : public AbstractEvent {
    std::string name;
    explicit EBNameEvent(const std::string& n)
        : AbstractEvent(typeid(EBNameEvent)), name(n) {}
};
struct EBNoSubscribersEvent : public AbstractEvent {
    EBNoSubscribersEvent() : AbstractEvent(typeid(EBNoSubscribersEvent)) {}
};

// RAII helper that clears EventBus on construction/destruction so each test
// starts with a clean state and no subscriptions leak into later tests.
struct EventBusFixture {
    EventBus& bus;
    EventBusFixture() : bus(EventBus::self()) { bus.clear(); }
    ~EventBusFixture() { bus.clear(); }
};

TEST(EventBusTest, Singleton) {
    // self() must always return the same instance.
    EventBus& a = EventBus::self();
    EventBus& b = EventBus::self();
    EXPECT_EQ(&a, &b);
}

TEST(EventBusTest, SubscribeReturnsUniqueIDs) {
    EventBusFixture fix;
    auto id1 = fix.bus.subscribe<EBSimpleEvent>([](const AbstractEvent&) {});
    auto id2 = fix.bus.subscribe<EBSimpleEvent>([](const AbstractEvent&) {});
    auto id3 = fix.bus.subscribe<EBSimpleEvent>([](const AbstractEvent&) {});
    EXPECT_NE(id1, id2);
    EXPECT_NE(id2, id3);
    EXPECT_NE(id1, id3);
}

TEST(EventBusTest, PublishAndPollBasic) {
    EventBusFixture fix;
    std::atomic<int> received{0};
    SubscriberID id = fix.bus.subscribe<EBSimpleEvent>([&](const AbstractEvent& e) {
        const auto& ev = static_cast<const EBSimpleEvent&>(e);
        EXPECT_EQ(ev.value, 42);
        received.fetch_add(1);
    });

    fix.bus.publish<EBSimpleEvent>(new EBSimpleEvent(42));
    EXPECT_EQ(received.load(), 0) << "publish only enqueues; pollEvents must fire it";

    fix.bus.pollEvents();
    EXPECT_EQ(received.load(), 1);

    // Ensure id is still valid (not erased by polling).
    (void)id;
}

TEST(EventBusTest, MultipleSubscribersSameType) {
    EventBusFixture fix;
    std::atomic<int> count{0};
    auto id1 = fix.bus.subscribe<EBSimpleEvent>([&](const AbstractEvent&) {
        count.fetch_add(1);
    });
    auto id2 = fix.bus.subscribe<EBSimpleEvent>([&](const AbstractEvent&) {
        count.fetch_add(1);
    });
    auto id3 = fix.bus.subscribe<EBSimpleEvent>([&](const AbstractEvent&) {
        count.fetch_add(1);
    });

    fix.bus.publish<EBSimpleEvent>(new EBSimpleEvent(1));
    fix.bus.pollEvents();
    EXPECT_EQ(count.load(), 3);

    (void)id1; (void)id2; (void)id3;
}

TEST(EventBusTest, PerSubscriberPublish) {
    EventBusFixture fix;
    std::atomic<int> only_one{0};
    std::atomic<int> not_me{0};

    auto id_target = fix.bus.subscribe<EBSimpleEvent>([&](const AbstractEvent&) {
        only_one.fetch_add(1);
    });
    auto id_other = fix.bus.subscribe<EBSimpleEvent>([&](const AbstractEvent&) {
        not_me.fetch_add(1);
    });

    // publish to specific subscriber id
    fix.bus.publish<EBSimpleEvent>(id_target, new EBSimpleEvent(7));
    fix.bus.pollEvents();
    EXPECT_EQ(only_one.load(), 1);
    EXPECT_EQ(not_me.load(), 0);

    // publish to unknown subscriber id must be a no-op
    fix.bus.publish<EBSimpleEvent>(99999, new EBSimpleEvent(9));
    fix.bus.pollEvents();
    EXPECT_EQ(only_one.load(), 1);
    EXPECT_EQ(not_me.load(), 0);

    (void)id_other;
}

TEST(EventBusTest, TypeIsolation) {
    EventBusFixture fix;
    std::atomic<int> simple_cnt{0};
    std::atomic<int> name_cnt{0};

    fix.bus.subscribe<EBSimpleEvent>([&](const AbstractEvent&) {
        simple_cnt.fetch_add(1);
    });
    fix.bus.subscribe<EBNameEvent>([&](const AbstractEvent&) {
        name_cnt.fetch_add(1);
    });

    // publish SimpleEvent — only Simple subscribers fire
    fix.bus.publish<EBSimpleEvent>(new EBSimpleEvent(1));
    fix.bus.pollEvents();
    EXPECT_EQ(simple_cnt.load(), 1);
    EXPECT_EQ(name_cnt.load(), 0);

    // publish NameEvent — only Name subscribers fire
    fix.bus.publish<EBNameEvent>(new EBNameEvent("hi"));
    fix.bus.pollEvents();
    EXPECT_EQ(simple_cnt.load(), 1);
    EXPECT_EQ(name_cnt.load(), 1);
}

TEST(EventBusTest, NoSubscribersPublishIsNoop) {
    EventBusFixture fix;
    // No subscribers registered for this type; publish must be safe.
    fix.bus.publish<EBNoSubscribersEvent>(new EBNoSubscribersEvent());
    EXPECT_NO_THROW(fix.bus.pollEvents());
}

TEST(EventBusTest, PollEventsIsIdempotentPerPublish) {
    EventBusFixture fix;
    std::atomic<int> count{0};
    fix.bus.subscribe<EBSimpleEvent>([&](const AbstractEvent&) {
        count.fetch_add(1);
    });

    fix.bus.publish<EBSimpleEvent>(new EBSimpleEvent(1));
    fix.bus.pollEvents();
    fix.bus.pollEvents();  // second poll must be a no-op
    EXPECT_EQ(count.load(), 1);
}

TEST(EventBusTest, PollEventsOnEmptyQueueIsNoop) {
    EventBusFixture fix;
    EXPECT_NO_THROW(fix.bus.pollEvents());
    EXPECT_NO_THROW(fix.bus.pollEvents());
}

TEST(EventBusTest, UnsubscribePreventsCallback) {
    EventBusFixture fix;
    std::atomic<int> called{0};
    auto id = fix.bus.subscribe<EBSimpleEvent>([&](const AbstractEvent&) {
        called.fetch_add(1);
    });

    fix.bus.unsubscribe<EBSimpleEvent>(id);
    fix.bus.publish<EBSimpleEvent>(new EBSimpleEvent(1));
    fix.bus.pollEvents();
    EXPECT_EQ(called.load(), 0);
}

TEST(EventBusTest, UnsubscribeNonexistentIDIsNoop) {
    EventBusFixture fix;
    EXPECT_NO_THROW(fix.bus.unsubscribe<EBSimpleEvent>(99999));
}

TEST(EventBusTest, PriorityOrdering) {
    EventBusFixture fix;
    std::vector<int> order;

    auto id_low  = fix.bus.subscribe<EBSimpleEvent>([&](const AbstractEvent&) {
        order.push_back(1);
    });
    auto id_high = fix.bus.subscribe<EBSimpleEvent>([&](const AbstractEvent&) {
        order.push_back(2);
    });

    // Manually publish two runners with different priorities.
    fix.bus.publish<EBSimpleEvent>(id_low,  new EBSimpleEvent(1), /*priority=*/0);
    fix.bus.publish<EBSimpleEvent>(id_high, new EBSimpleEvent(2), /*priority=*/100);
    fix.bus.pollEvents();

    ASSERT_EQ(order.size(), 2u);
    EXPECT_EQ(order[0], 2) << "Higher priority must run first";
    EXPECT_EQ(order[1], 1);
}

TEST(EventBusTest, ClearRemovesAllSubscribers) {
    EventBusFixture fix;
    std::atomic<int> count{0};
    fix.bus.subscribe<EBSimpleEvent>([&](const AbstractEvent&) {
        count.fetch_add(1);
    });
    fix.bus.subscribe<EBNameEvent>([&](const AbstractEvent&) {
        count.fetch_add(1);
    });

    fix.bus.clear();

    fix.bus.publish<EBSimpleEvent>(new EBSimpleEvent(1));
    fix.bus.publish<EBNameEvent>(new EBNameEvent("x"));
    fix.bus.pollEvents();
    EXPECT_EQ(count.load(), 0);
}

TEST(EventBusTest, MultiplePublishBeforeSinglePoll) {
    EventBusFixture fix;
    std::atomic<int> count{0};
    auto id = fix.bus.subscribe<EBSimpleEvent>([&](const AbstractEvent&) {
        count.fetch_add(1);
    });

    for (int i = 0; i < 5; ++i) {
        fix.bus.publish<EBSimpleEvent>(new EBSimpleEvent(i));
    }
    fix.bus.pollEvents();
    EXPECT_EQ(count.load(), 5);
    (void)id;
}

TEST(EventBusTest, PerSubscriberPublishMixed) {
    EventBusFixture fix;
    std::atomic<int> a{0};
    std::atomic<int> b{0};
    auto idA = fix.bus.subscribe<EBSimpleEvent>([&](const AbstractEvent&) {
        a.fetch_add(1);
    });
    auto idB = fix.bus.subscribe<EBSimpleEvent>([&](const AbstractEvent&) {
        b.fetch_add(1);
    });

    // publish(a) + publish(all) — a receives twice, b receives once
    fix.bus.publish<EBSimpleEvent>(idA, new EBSimpleEvent(1));
    fix.bus.publish<EBSimpleEvent>(new EBSimpleEvent(2));  // all
    fix.bus.pollEvents();

    EXPECT_EQ(a.load(), 2);
    EXPECT_EQ(b.load(), 1);
}

TEST(EventBusTest, PollEventsFromWrongThreadThrows) {
    EventBusFixture fix;
    std::atomic<bool> threw{false};

    std::thread other([&] {
        try {
            fix.bus.pollEvents();
        } catch (const std::runtime_error&) {
            threw.store(true);
        }
    });
    other.join();
    EXPECT_TRUE(threw.load())
        << "pollEvents called from a different thread must throw";
}

int main(int argc, char* argv[]) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}


/*************************************************************************************
 * MIT License                                                                       *
 *                                                                                   *
 * Copyright (c) 2026 CatIsNotFound                                                  *
 *                                                                                   *
 * Permission is hereby granted, free of charge, to any person obtaining a copy      *
 * of this software and associated documentation files (the "Software"), to deal     *
 * in the Software without restriction, including without limitation the rights      *
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell         *
 * copies of the Software, and to permit persons to whom the Software is             *
 * furnished to do so, subject to the following conditions:                          *
 *                                                                                   *
 * The above copyright notice and this permission notice shall be included in all    *
 * copies or substantial portions of the Software.                                   *
 *                                                                                   *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR        *
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,          *
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE       *
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER            *
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,     *
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE     *
 * SOFTWARE.                                                                         *
 *                                                                                   *
 *************************************************************************************/
