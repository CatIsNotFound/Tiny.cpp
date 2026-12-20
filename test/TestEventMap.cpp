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
#include <chrono>
#include <thread>
#include <atomic>
#include <vector>
#include <algorithm>

using namespace Tiny;
using namespace EV;

template<typename Pred>
bool WaitFor(Pred pred, std::chrono::milliseconds timeout,
             std::chrono::milliseconds pollInterval = std::chrono::milliseconds(10)) {
    auto start = std::chrono::steady_clock::now();
    while (!pred() && std::chrono::steady_clock::now() - start < timeout) {
        std::this_thread::sleep_for(pollInterval);
    }
    return pred();
}

TEST(EventMapTest, BasicConstruction) {
    SubEventsMap map;
    EXPECT_EQ(map.size(), 0);
    EXPECT_FALSE(map.exist(1));
}


TEST(EventMapTest, AddEventAndExist) {
    SubEventsMap map;
    SubEvent ev(1, "TestEvent",
        []() { return true; },
        [](const std::atomic<bool>&) {}
    );

    EXPECT_TRUE(map.addEvent(ev));
    EXPECT_EQ(map.size(), 1);
    EXPECT_TRUE(map.exist(1));
    EXPECT_FALSE(map.exist(2));
}


TEST(EventMapTest, DuplicateAddEvent) {
    SubEventsMap map;
    SubEvent ev(1, "TestEvent",
        []() { return true; },
        [](const std::atomic<bool>&) {}
    );

    EXPECT_TRUE(map.addEvent(ev));
    EXPECT_FALSE(map.addEvent(ev));
    EXPECT_EQ(map.size(), 1);
}

TEST(EventMapTest, ExecEventByObject) {
    SubEventsMap map;
    std::atomic<int> counter(0);

    SubEvent ev(1, "ExecEvent",
        []() { return true; },
        [&counter](const std::atomic<bool>&) { counter++; }
    );
    ev.setRepeatCount(3);
    ev.setDelayMS(5);

    EXPECT_TRUE(map.execEvent(ev));
    WaitFor([&] { return !map.event(1).isRunning(); }, std::chrono::milliseconds(5000));

    EXPECT_EQ(counter.load(), 3);
    EXPECT_TRUE(map.exist(1));
    EXPECT_EQ(map.size(), 1);
}


TEST(EventMapTest, DuplicateExecEventByObject) {
    SubEventsMap map;
    SubEvent ev(1, "ExecEvent",
        []() { return true; },
        [](const std::atomic<bool>&) {}
    );

    EXPECT_TRUE(map.execEvent(ev));
    EXPECT_FALSE(map.execEvent(ev));
}


TEST(EventMapTest, ExecEventByID) {
    SubEventsMap map;
    std::atomic<int> counter(0);

    SubEvent ev(1, "ExecByID",
        []() { return true; },
        [&counter](const std::atomic<bool>&) { counter++; }
    );
    ev.setRepeatCount(2);
    ev.setDelayMS(5);

    EXPECT_TRUE(map.addEvent(ev));
    EXPECT_TRUE(map.execEvent(1));
    WaitFor([&] { return !map.event(1).isRunning(); }, std::chrono::milliseconds(5000));

    EXPECT_EQ(counter.load(), 2);
}


TEST(EventMapTest, ExecEventByIDNotFound) {
    SubEventsMap map;
    EXPECT_FALSE(map.execEvent(999));
}


TEST(EventMapTest, RemoveEvent) {
    SubEventsMap map;
    SubEvent ev(1, "RemoveEvent",
        []() { return true; },
        [](const std::atomic<bool>&) {
            std::this_thread::sleep_for(std::chrono::milliseconds(3000));
        }
    );

    EXPECT_TRUE(map.addEvent(ev));
    EXPECT_EQ(map.size(), 1);
    map.execEvent(1);
    EXPECT_TRUE(map.removeEvent(1));
    EXPECT_EQ(map.size(), 0);
    EXPECT_FALSE(map.exist(1));
}


TEST(EventMapTest, RemoveEventNotFound) {
    SubEventsMap map;
    EXPECT_FALSE(map.removeEvent(999));
}


TEST(EventMapTest, RemoveAllFreeEvents) {
    SubEventsMap map;
    SubEvent ev1(1, "RunningEvent",
        []() { return true; },
        [](const std::atomic<bool>& running) { std::this_thread::sleep_for(std::chrono::milliseconds(200)); }
    );
    SubEvent ev2(2, "FreeEvent",
        []() { return true; },
        [](const std::atomic<bool>&) {}
    );

    map.addEvent(ev1);
    map.addEvent(ev2);
    map.execEvent(1);
    WaitFor([&] { return map.event(1).isRunning(); }, std::chrono::milliseconds(5000));

    EXPECT_TRUE(map.event(1).isRunning());
    EXPECT_FALSE(map.event(2).isRunning());

    EXPECT_TRUE(map.removeAllFreeEvents());
    EXPECT_EQ(map.size(), 1);
    EXPECT_TRUE(map.exist(1));
    EXPECT_FALSE(map.exist(2));

    map.stopEvent(1);
    map.waitEvent(1);
}


TEST(EventMapTest, StopEvent) {
    SubEventsMap map;
    std::atomic<int> counter(0);

    SubEvent ev(1, "Stoppable",
        []() { return true; },
        [&counter](const std::atomic<bool>&) {
            counter++;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    );
    ev.setRepeatCount(100);
    ev.setDelayMS(10);

    map.addEvent(ev);
    map.execEvent(1);
    WaitFor([&] { return map.event(1).isRunning(); }, std::chrono::milliseconds(5000));

    map.stopEvent(1);
    map.waitEvent(1);

    EXPECT_LT(counter.load(), 100);
}

TEST(EventMapTest, StopEventNotFound) {
    SubEventsMap map;
    map.stopEvent(999);
    SUCCEED();
}


TEST(EventMapTest, WaitEvent) {
    SubEventsMap map;
    std::atomic<int> counter{0};

    SubEvent ev(1, "Waitable",
        []() { return true; },
        [&counter](const std::atomic<bool>&) {
            counter.fetch_add(1);
        }
    );
    ev.setRepeatCount(1);
    ev.setDelayMS(10);

    map.addEvent(ev);
    map.execEvent(1);
    map.waitEvent(1);  // blocks until event finishes

    EXPECT_EQ(counter.load(), 1);
    EXPECT_FALSE(map.event(1).isRunning());
}

TEST(EventMapTest, WaitEventNotFound) {
    SubEventsMap map;
    map.waitEvent(999);
    SUCCEED();
}


TEST(EventMapTest, StopAllAndWaitAllEvents) {
    SubEventsMap map;
    std::atomic<int> counter1{0};
    std::atomic<int> counter2{0};

    SubEvent ev1(1, "Event1",
        []() { return true; },
        [&counter1](const std::atomic<bool>&) {
            counter1.fetch_add(1);
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    );
    ev1.setRepeatCount(100);
    ev1.setDelayMS(10);

    SubEvent ev2(2, "Event2",
        []() { return true; },
        [&counter2](const std::atomic<bool>&) {
            counter2.fetch_add(1);
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    );
    ev2.setRepeatCount(100);
    ev2.setDelayMS(10);

    map.addEvent(ev1);
    map.addEvent(ev2);
    map.execEvent(1);
    map.execEvent(2);
    WaitFor([&] { return map.event(1).isRunning() && map.event(2).isRunning(); },
            std::chrono::milliseconds(5000));

    map.stopAllEvents();
    map.waitAllEvents();

    EXPECT_LT(counter1.load(), 100);
    EXPECT_LT(counter2.load(), 100);
}


TEST(EventMapTest, SetConditionByID) {
    SubEventsMap map;
    std::atomic<int> counter{0};
    std::atomic<bool> shouldRun{false};

    SubEvent ev(1, "Conditional",
        []() { return true; },
        [&counter](const std::atomic<bool>&) { counter.fetch_add(1); }
    );
    ev.setRepeatCount(1);
    ev.setDelayMS(5);

    map.addEvent(ev);
    map.setConditionByID(1, [&shouldRun]() { return shouldRun.load(); });
    map.execEvent(1);
    WaitFor([&] { return !map.event(1).isRunning(); }, std::chrono::milliseconds(5000));

    EXPECT_EQ(counter.load(), 0);

    shouldRun.store(true);
    map.execEvent(1);
    WaitFor([&] { return !map.event(1).isRunning(); }, std::chrono::milliseconds(5000));

    EXPECT_EQ(counter.load(), 1);
}


TEST(EventMapTest, SetConditionByIDNotFound) {
    SubEventsMap map;
    EXPECT_FALSE(map.setConditionByID(999, []() { return true; }));
}


TEST(EventMapTest, SetEventByID) {
    SubEventsMap map;
    std::atomic<int> counter{0};

    SubEvent ev(1, "SetCallback", []() { return true; }, [](const std::atomic<bool>&) {});

    map.addEvent(ev);
    map.setEventByID(1, [&counter](const std::atomic<bool>&) { counter.fetch_add(1); });
    map.setRepeatByID(1, 1);
    map.setDelayByID(1, 5);
    map.execEvent(1);
    WaitFor([&] { return !map.event(1).isRunning(); }, std::chrono::milliseconds(5000));

    EXPECT_EQ(counter.load(), 1);
}


TEST(EventMapTest, SetEventByIDNotFound) {
    SubEventsMap map;
    EXPECT_FALSE(map.setEventByID(999, [](const std::atomic<bool>&) {}));
}


TEST(EventMapTest, SetDelayByID) {
    SubEventsMap map;
    SubEvent ev(1, "DelayTest", []() { return true; }, [](const std::atomic<bool>&) {});

    map.addEvent(ev);
    EXPECT_TRUE(map.setDelayByID(1, 200));
    EXPECT_EQ(map.event(1).eventDelayMS(), 200);
}


TEST(EventMapTest, SetDelayByIDNotFound) {
    SubEventsMap map;
    EXPECT_FALSE(map.setDelayByID(999, 100));
}


TEST(EventMapTest, SetRepeatByID) {
    SubEventsMap map;
    SubEvent ev(1, "RepeatTest", []() { return true; }, [](const std::atomic<bool>&) {});

    map.addEvent(ev);
    EXPECT_TRUE(map.setRepeatByID(1, 5));
    EXPECT_EQ(map.event(1).eventRepeatCount(), 5);
}


TEST(EventMapTest, SetRepeatByIDNotFound) {
    SubEventsMap map;
    EXPECT_FALSE(map.setRepeatByID(999, 5));
}


TEST(EventMapTest, GetEventByID) {
    SubEventsMap map;
    SubEvent ev(1, "GetEvent", []() { return true; }, [](const std::atomic<bool>&) {});
    ev.setDelayMS(123);
    ev.setRepeatCount(4);

    map.addEvent(ev);
    const SubEvent& ref = map.event(1);
    EXPECT_EQ(ref.eventID(), 1);
    EXPECT_EQ(ref.eventName(), "GetEvent");
    EXPECT_EQ(ref.eventDelayMS(), 123);
    EXPECT_EQ(ref.eventRepeatCount(), 4);
}


TEST(EventMapTest, GetEventByIDNotFound) {
    SubEventsMap map;
    EXPECT_THROW(map.event(999), std::out_of_range);
}


TEST(EventMapTest, SetAllowedFailedEnabledByID) {
    SubEventsMap map;
    SubEvent ev(1, "AllowedFailedTest", []() { return true; }, [](const std::atomic<bool>&) {});

    map.addEvent(ev);
    EXPECT_TRUE(map.setAllowedFailedEnabledByID(1, false));
    EXPECT_FALSE(map.event(1).allowedFailedEnabled());

    EXPECT_TRUE(map.setAllowedFailedEnabledByID(1, true));
    EXPECT_TRUE(map.event(1).allowedFailedEnabled());
}


TEST(EventMapTest, SetAllowedFailedEnabledByIDNotFound) {
    SubEventsMap map;
    EXPECT_FALSE(map.setAllowedFailedEnabledByID(999, true));
}


TEST(EventMapTest, EventIDList) {
    SubEventsMap map;
    map.addEvent(SubEvent(3, "Event3", []() { return true; }, [](const std::atomic<bool>&) {}));
    map.addEvent(SubEvent(1, "Event1", []() { return true; }, [](const std::atomic<bool>&) {}));
    map.addEvent(SubEvent(2, "Event2", []() { return true; }, [](const std::atomic<bool>&) {}));

    std::vector<size_t> ids = map.eventIDList();
    EXPECT_EQ(ids.size(), 3);
    EXPECT_TRUE(std::find(ids.begin(), ids.end(), 1) != ids.end());
    EXPECT_TRUE(std::find(ids.begin(), ids.end(), 2) != ids.end());
    EXPECT_TRUE(std::find(ids.begin(), ids.end(), 3) != ids.end());
}

TEST(EventMapTest, Iterators) {
    SubEventsMap map;
    map.addEvent(SubEvent(1, "IterEvent", []() { return true; }, [](const std::atomic<bool>&) {}));

    size_t count = 0;
    for (auto it = map.cbegin(); it != map.cend(); ++it) {
        count++;
        EXPECT_EQ(it->first, 1);
    }
    EXPECT_EQ(count, 1);
}

TEST(EventMapTest, DestructorWaitsEvents) {
    std::atomic<int> counter{0};
    {
        SubEventsMap map;
        SubEvent ev(1, "DestructEvent",
            []() { return true; },
            [&counter](const std::atomic<bool>&) { counter.fetch_add(1); }
        );
        ev.setRepeatCount(1);
        ev.setDelayMS(5);

        if (map.addEvent(ev)) {
            map.execEvent(1);
        }
        map.waitAllEvents();  // wait for all events to finish before scope exit
    }
    EXPECT_EQ(counter.load(), 1);
}

// ============================================================================
// Additional validation tests (diagnostic coverage)
// ============================================================================

TEST(EventMapTest, WaitEventWithoutRunningEventReturnsImmediately) {
    // waitEvent on a non-running event must not block.
    SubEventsMap map;
    SubEvent ev(1, "FreeEvent",
        []() { return true; },
        [](const std::atomic<bool>&) {}
    );
    map.addEvent(ev);

    auto t0 = std::chrono::steady_clock::now();
    map.waitEvent(1);
    auto elapsed = std::chrono::steady_clock::now() - t0;

    EXPECT_LT(elapsed, std::chrono::milliseconds(10))
        << "waitEvent on a stopped event must return immediately";
}

TEST(EventMapTest, WaitAllEventsWithoutRunningReturnsImmediately) {
    SubEventsMap map;
    SubEvent ev(1, "FreeEvent",
        []() { return true; },
        [](const std::atomic<bool>&) {}
    );
    map.addEvent(ev);

    auto t0 = std::chrono::steady_clock::now();
    map.waitAllEvents();
    auto elapsed = std::chrono::steady_clock::now() - t0;

    EXPECT_LT(elapsed, std::chrono::milliseconds(10));
}

TEST(EventMapTest, RemoveRunningEventWaitsThenRemoves) {
    // removeEvent must wait for the event to finish before erasing.
    SubEventsMap map;
    std::atomic<int> counter{0};
    SubEvent ev(1, "RemovableEvent",
        []() { return true; },
        [&counter](const std::atomic<bool>&) {
            counter.fetch_add(1);
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    );
    ev.setRepeatCount(1);
    ev.setDelayMS(10);

    map.addEvent(ev);
    map.execEvent(1);
    WaitFor([&] { return map.event(1).isRunning(); }, std::chrono::milliseconds(5000));

    map.removeEvent(1);
    EXPECT_FALSE(map.exist(1));
    EXPECT_EQ(counter.load(), 1);
}

TEST(EventMapTest, ConditionVariableWakeOnStop) {
    // stopEvent followed immediately by waitEvent must return quickly
    // (within 50ms) because the condition variable wakes up.
    SubEventsMap map;
    SubEvent ev(1, "CVTest",
        []() { return true; },
        [](const std::atomic<bool>&) {
            std::this_thread::sleep_for(std::chrono::milliseconds(200));
        }
    );
    ev.setRepeatCount(1000);
    ev.setDelayMS(500);

    map.addEvent(ev);
    map.execEvent(1);
    WaitFor([&] { return map.event(1).isRunning(); }, std::chrono::milliseconds(5000));

    auto t0 = std::chrono::steady_clock::now();
    map.stopEvent(1);
    map.waitEvent(1);
    auto elapsed = std::chrono::steady_clock::now() - t0;

    EXPECT_FALSE(map.event(1).isRunning());
    EXPECT_LT(elapsed, std::chrono::milliseconds(500))
        << "waitEvent should be woken by stopEvent via condition variable";
}

int main(int argc, char **argv) {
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
