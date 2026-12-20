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

TEST(EventTest, BasicConstruction) {
    SubEvent ev(1, "TestEvent");
    EXPECT_EQ(ev.eventID(), 1);
    EXPECT_EQ(ev.eventName(), "TestEvent");
    EXPECT_FALSE(ev.isRunning());
    EXPECT_FALSE(ev.hasEvent());
}

TEST(EventTest, FullConstruction) {
    auto condition = []() { return true; };
    auto callback = [](const std::atomic<bool>&) {};
    
    SubEvent ev(2, "FullEvent", condition, callback);
    EXPECT_EQ(ev.eventID(), 2);
    EXPECT_EQ(ev.eventName(), "FullEvent");
    EXPECT_TRUE(ev.hasEvent());
}

TEST(EventTest, EventOnlyConstruction) {
    auto callback = [](const std::atomic<bool>&) {};

    SubEvent ev(3, "EventOnly", callback);
    EXPECT_EQ(ev.eventID(), 3);
    EXPECT_EQ(ev.eventName(), "EventOnly");
    EXPECT_TRUE(ev.hasEvent());
    EXPECT_FALSE(ev.isRunning());
}

TEST(EventTest, PropertySetters) {
    SubEvent ev(1, "Original");
    
    ev.setID(10);
    EXPECT_EQ(ev.eventID(), 10);
    
    ev.setName("Modified");
    EXPECT_EQ(ev.eventName(), "Modified");
    
    ev.setDelayMS(500);
    EXPECT_EQ(ev.eventDelayMS(), 500);
    
    ev.setRepeatCount(5);
    EXPECT_EQ(ev.eventRepeatCount(), 5);
}

TEST(EventTest, CallbackSetters) {
    SubEvent ev(1, "CallbackTest");
    
    EXPECT_FALSE(ev.hasEvent());
    
    ev.setEvent([](const std::atomic<bool>&) {});
    EXPECT_TRUE(ev.hasEvent());
    
    ev.setCondition([]() { return true; });
}

TEST(EventTest, CopyConstruction) {
    auto condition = []() { return true; };
    auto callback = [](const std::atomic<bool>&) {};
    
    SubEvent ev1(1, "Original", condition, callback);
    ev1.setDelayMS(100);
    ev1.setRepeatCount(3);
    
    SubEvent ev2(ev1);
    
    EXPECT_EQ(ev2.eventID(), 1);
    EXPECT_EQ(ev2.eventName(), "Original");
    EXPECT_EQ(ev2.eventDelayMS(), 100);
    EXPECT_EQ(ev2.eventRepeatCount(), 3);
    EXPECT_TRUE(ev2.hasEvent());
}

TEST(EventTest, CopyAssignment) {
    auto condition = []() { return true; };
    auto callback = [](const std::atomic<bool>&) {};
    
    SubEvent ev1(1, "Source", condition, callback);
    ev1.setDelayMS(200);
    
    SubEvent ev2(2, "Target");
    ev2 = ev1;
    
    EXPECT_EQ(ev2.eventID(), 1);
    EXPECT_EQ(ev2.eventName(), "Source");
    EXPECT_EQ(ev2.eventDelayMS(), 200);
    EXPECT_FALSE(ev2.isRunning());
}

TEST(EventTest, CopyWhenThreadRunning) {
    std::atomic<int> counter{0};
    auto cond = []() { return true; };
    auto ev = [&counter](const std::atomic<bool>& f) {
        counter.fetch_add(1);
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    };

    SubEvent e1(1, "event 1", cond, ev);
    e1.setDelayMS(10);
    e1.setRepeatCount(3);
    e1.run();

    WaitFor([&] { return !e1.isRunning(); }, std::chrono::milliseconds(5000));
    EXPECT_FALSE(e1.isRunning());

    SubEvent e2(2, "event 2", cond, ev);
    e2.setDelayMS(10);
    e2.setRepeatCount(100);
    e1 = e2;
    e1.run();

    WaitFor([&] { return counter.load() >= 5; }, std::chrono::milliseconds(5000));

    EXPECT_EQ(e1.eventID(), e2.eventID());
    EXPECT_EQ(e1.eventName(), e2.eventName());
    EXPECT_TRUE(e1.isRunning());
    EXPECT_EQ(e1.eventDelayMS(), 10);

    e1.stop();
    WaitFor([&] { return !e1.isRunning(); }, std::chrono::milliseconds(5000));
    EXPECT_FALSE(e1.isRunning());
}


TEST(EventTest, BasicExecution) {
    std::atomic<int> counter{0};
    
    SubEvent ev(1, "Counter", 
        []() { return true; },
        [&counter](const std::atomic<bool>&) { counter++; }
    );
    ev.setRepeatCount(3);
    ev.setDelayMS(50);
    
    ev.run();
    WaitFor([&] { return !ev.isRunning(); }, std::chrono::milliseconds(5000));
    EXPECT_EQ(counter.load(), 3);
    EXPECT_FALSE(ev.isRunning());
    EXPECT_EQ(ev.executionCount(), 3);
}

TEST(EventTest, ConditionCheck) {
    std::atomic<int> counter{0};
    std::atomic<bool> shouldRun{false};
    
    SubEvent ev(1, "Conditional",
        [&shouldRun]() { return shouldRun.load(); },
        [&counter](const std::atomic<bool>&) { counter.fetch_add(1); }
    );
    ev.setRepeatCount(1);
    ev.setDelayMS(50);
    ev.setAllowedFailedEnabled(false);
    
    ev.run();
    WaitFor([&] { return !ev.isRunning(); }, std::chrono::milliseconds(5000));
    
    EXPECT_EQ(counter.load(), 0);
    
    shouldRun.store(true);
    ev.run();
    WaitFor([&] { return !ev.isRunning(); }, std::chrono::milliseconds(5000));
    
    EXPECT_EQ(counter.load(), 1);
}

TEST(EventTest, StopExecution) {
    std::atomic<int> counter{0};
    
    SubEvent ev(1, "Stoppable",
        []() { return true; },
        [&counter](const std::atomic<bool>& running) { 
            counter++;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    );
    ev.setRepeatCount(100);
    ev.setDelayMS(50);
    
    ev.run();
    WaitFor([&] { return ev.isRunning(); }, std::chrono::milliseconds(5000));
    
    ev.stop();
    WaitFor([&] { return !ev.isRunning(); }, std::chrono::milliseconds(5000));
    
    EXPECT_FALSE(ev.isRunning());
    EXPECT_LT(counter.load(), 100);
}

TEST(EventTest, DelayExecution) {
    // NOTE: SubEvent::delay is the interval *after* each callback invocation,
    // not a pre-execution delay. So the first invocation fires quickly.
    std::atomic<int> counter{0};

    SubEvent ev(1, "Delayed",
        []() { return true; },
        [&](const std::atomic<bool>&) { counter.fetch_add(1); }
    );
    ev.setRepeatCount(3);
    ev.setDelayMS(150);

    auto run_time = std::chrono::steady_clock::now();
    ev.run();
    // Wait for the event to fully finish (not just counter==3,
    // because the event stops *after* the last callback returns).
    WaitFor([&] { return !ev.isRunning(); }, std::chrono::milliseconds(5000));

    EXPECT_EQ(counter.load(), 3);
    EXPECT_FALSE(ev.isRunning());

    // total time should be >= 2*150ms (two post-callback delays)
    auto total_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now() - run_time).count();
    EXPECT_GE(total_ms, 300) << "Expected 2 delay intervals of 150ms each";
}

TEST(EventTest, RepeatCount) {
    std::atomic<int> counter{0};
    
    SubEvent ev(1, "Limited",
        []() { return true; },
        [&counter](const std::atomic<bool>&) { counter++; }
    );
    ev.setRepeatCount(5);
    ev.setDelayMS(20);
    
    ev.run();
    
    WaitFor([&] { return !ev.isRunning(); }, std::chrono::milliseconds(5000));
    
    EXPECT_EQ(counter.load(), 5);
    EXPECT_FALSE(ev.isRunning());
}

TEST(EventTest, RunningState) {
    SubEvent ev(1, "StateTest",
        []() { return true; },
        [](const std::atomic<bool>&) { std::this_thread::sleep_for(std::chrono::milliseconds(500)); }
    );
    ev.setRepeatCount(1);
    
    EXPECT_FALSE(ev.isRunning());
    
    ev.run();
    WaitFor([&] { return ev.isRunning(); }, std::chrono::milliseconds(5000));
    EXPECT_TRUE(ev.isRunning());
    
    WaitFor([&] { return !ev.isRunning(); }, std::chrono::milliseconds(5000));
    EXPECT_FALSE(ev.isRunning());
}

TEST(EventTest, RerunEvent) {
    std::atomic<int> counter{0};
    
    SubEvent ev(1, "Rerunnable",
        []() { return true; },
        [&counter](const std::atomic<bool>&) { ++counter; }
    );
    ev.setRepeatCount(2);
    ev.setDelayMS(20);
    
    ev.run();
    WaitFor([&] { return !ev.isRunning(); }, std::chrono::milliseconds(5000));
    EXPECT_EQ(counter.load(), 2);
    
    ev.run();
    WaitFor([&] { return !ev.isRunning(); }, std::chrono::milliseconds(5000));
    EXPECT_EQ(counter.load(), 4);
}

TEST(EventTest, NoCallback) {
    SubEvent ev(1, "NoCallback", []() { return true; }, nullptr);
    
    EXPECT_FALSE(ev.hasEvent());
    
    ev.run();

    WaitFor([&] { return !ev.isRunning(); }, std::chrono::milliseconds(5000));
    
    EXPECT_FALSE(ev.isRunning());
    EXPECT_EQ(ev.executionCount(), 0);
}

TEST(EventTest, NoCondition) {
    std::atomic<uint8_t> executed{0};
    
    SubEvent ev(1, "NoCondition");
    ev.setEvent([&executed](const std::atomic<bool>&) { executed.fetch_add(1); });
    ev.setRepeatCount(1);
    ev.setDelayMS(20);
    ev.run();
    
    WaitFor([&] { return !ev.isRunning(); }, std::chrono::milliseconds(5000));
    
    EXPECT_EQ(executed.load(), 1);
    EXPECT_EQ(ev.executionCount(), 1);
}

TEST(EventTest, ExecutionCount) {
    std::atomic<int> counter{0};

    SubEvent ev(1, "ExecCount",
        []() { return true; },
        [&counter](const std::atomic<bool>&) { counter++; }
    );
    ev.setRepeatCount(3);
    ev.setDelayMS(5);

    EXPECT_EQ(ev.executionCount(), 0);

    ev.run();
    WaitFor([&] { return !ev.isRunning(); }, std::chrono::milliseconds(5000));

    EXPECT_EQ(ev.executionCount(), 3u);
    EXPECT_EQ(counter.load(), 3);
}

TEST(EventTest, AllowedFailedDefault) {
    SubEvent ev(1, "Test");
    EXPECT_TRUE(ev.allowedFailedEnabled());
}

TEST(EventTest, SetAllowedFailedEnabled) {
    SubEvent ev(1, "Test");

    ev.setAllowedFailedEnabled(false);
    EXPECT_FALSE(ev.allowedFailedEnabled());

    ev.setAllowedFailedEnabled(true);
    EXPECT_TRUE(ev.allowedFailedEnabled());
}

// ============================================================================
// Additional validation tests (diagnostic coverage)
// ============================================================================

TEST(EventTest, RunIdempotent) {
    // run() must be a no-op when the event is already running.
    std::atomic<int> counter{0};
    SubEvent ev(1, "Idempotent",
        []() { return true; },
        [&counter](const std::atomic<bool>&) {
            counter.fetch_add(1);
            std::this_thread::sleep_for(std::chrono::milliseconds(200));
        }
    );
    ev.setRepeatCount(1);
    ev.setDelayMS(0);

    ev.run();
    WaitFor([&] { return ev.isRunning(); }, std::chrono::milliseconds(5000));

    // A second run() call while running must not restart anything.
    int before = counter.load();
    ev.run();
    WaitFor([&] { return !ev.isRunning(); }, std::chrono::milliseconds(5000));

    EXPECT_EQ(counter.load(), before + 1)
        << "Running event must be idempotent — no extra invocations";
}

TEST(EventTest, StopsWaitForExitsCleanly) {
    // Verify that stop() unblocks the internal wait_for inside loop().
    std::atomic<int> counter{0};
    SubEvent ev(1, "StoppableWait",
        []() { return true; },
        [&counter](const std::atomic<bool>&) {
            counter.fetch_add(1);
        }
    );
    ev.setRepeatCount(1000);
    ev.setDelayMS(500);  // long delay, so it will be sleeping

    ev.run();
    WaitFor([&] { return counter.load() >= 1; }, std::chrono::milliseconds(5000));

    // Now it is waiting. stop() should break the wait quickly.
    auto t0 = std::chrono::steady_clock::now();
    ev.stop();
    WaitFor([&] { return !ev.isRunning(); }, std::chrono::milliseconds(5000));
    auto elapsed = std::chrono::steady_clock::now() - t0;

    EXPECT_FALSE(ev.isRunning());
    // Without a wake signal we would have to wait up to 500 ms;
    // with the con_var.notify_all() inside stop() it should be much faster.
    EXPECT_LT(elapsed, std::chrono::milliseconds(400))
        << "stop() must interrupt sleeping delay via condition variable";
}

TEST(EventTest, ExceptionInCallbackDoesNotCrash) {
    // A callback that throws std::exception must be caught inside loop()
    // and the event must stop cleanly.
    SubEvent ev(1, "Thrower",
        []() { return true; },
        [](const std::atomic<bool>&) {
            throw std::runtime_error("intentional");
        }
    );
    ev.setRepeatCount(10);
    ev.setDelayMS(0);

    ev.run();
    WaitFor([&] { return !ev.isRunning(); }, std::chrono::milliseconds(5000));
    EXPECT_FALSE(ev.isRunning());
}

TEST(EventTest, ExceptionInCallbackCausesOneAttempt) {
    // With AllowedFailedEnabled=true (default), one failed attempt still counts.
    std::atomic<int> attempts{0};
    SubEvent ev(1, "ThrowOnce",
        []() { return true; },
        [&attempts](const std::atomic<bool>&) {
            attempts.fetch_add(1);
            throw std::runtime_error("boom");
        }
    );
    ev.setRepeatCount(10);
    ev.setDelayMS(0);

    ev.run();
    WaitFor([&] { return !ev.isRunning(); }, std::chrono::milliseconds(5000));
    EXPECT_FALSE(ev.isRunning());
    EXPECT_EQ(attempts.load(), 1);  // only called once before it stops
}

TEST(EventTest, DestructorJoinsThread) {
    // Destroying a running event must wait for its thread to finish.
    std::atomic<int> counter{0};
    {
        SubEvent ev(1, "Dying",
            []() { return true; },
            [&counter](const std::atomic<bool>&) {
                counter.fetch_add(1);
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
            }
        );
        ev.setRepeatCount(100);
        ev.setDelayMS(10);
        ev.run();
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        WaitFor([&] { return ev.isRunning(); }, std::chrono::milliseconds(5000));
    }
    // Scope exited; the destructor should have joined before we reach here.
    // Just verify we didn't crash and the counter is reasonable.
    EXPECT_GE(counter.load(), 1);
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