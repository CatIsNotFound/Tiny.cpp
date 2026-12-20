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

#ifndef TINY_CPP_EVENTS_HPP
#define TINY_CPP_EVENTS_HPP

#include <string>
#include <functional>
#include <mutex>
#include <thread>
#include <atomic>
#include <condition_variable>
#include <vector>
#include <deque>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
#include <typeindex>
#include <cstdint>

#if defined(__clang__) || defined(__GNUC__)
#   define API_DEPRECATED(msg) __attribute__((deprecated(msg)))
#elif defined(_MSC_VER)
#   define API_DEPRECATED(msg) __declspec(deprecated(msg))
#else
#   define API_DEPRECATED(msg)
#endif

namespace Tiny {
    namespace EV {
        class SubEventsMap;
        class SubEvent {
            friend class SubEventsMap;
        public:
            SubEvent(uint32_t id, std::string name,
                const std::function<bool()>& condition,
                const std::function<void(const std::atomic<bool>&)>& event);
            SubEvent(uint32_t id, std::string name,
                const std::function<void(const std::atomic<bool>&)>& event);
            SubEvent(uint32_t id, std::string name);
            SubEvent(const SubEvent&);
            virtual ~SubEvent();
            SubEvent& operator=(const SubEvent&);
            void setID(uint32_t id);
            void setName(const std::string& name);
            void setDelayMS(uint32_t delay);
            void setRepeatCount(uint32_t count);
            void setCondition(const std::function<bool()>& condition);
            void setAllowedFailedEnabled(bool enabled);
            void setEvent(const std::function<void(const std::atomic<bool>&)>& callback);
            uint32_t eventID() const;
            const std::string& eventName() const;
            uint32_t eventDelayMS() const;
            uint32_t eventRepeatCount() const;
            uint32_t executionCount() const;
            bool isRunning() const;
            bool hasEvent() const;
            bool allowedFailedEnabled() const;
            void run();
            void stop();
        private:
            void loop();
            uint32_t _id{};
            std::atomic<bool> _is_load_event{}, _needs_destroy{};
            std::atomic<bool> _is_running{}, _allowed_failed{true};
            std::string _name{};
            std::function<void(const std::atomic<bool>&)> _event{};
            std::function<bool()> _condition{};
            std::thread _thread{};
            std::atomic<uint32_t> _delay{1000};
            std::atomic<uint32_t> _exec_count{1}, _now_cnt{}, _attempt_cnt{};
            std::mutex _mutex{}, _sh_mutex{};
            std::condition_variable _con_var{}, _run_var{}, _check_running_var{};
        };

        class SubEventsMap {
        public:
            using constIter = std::unordered_map<size_t, SubEvent>::const_iterator;

            SubEventsMap();
            ~SubEventsMap();

            bool execEvent(const SubEvent& event);
            bool execEvent(size_t event_id);
            bool addEvent(const SubEvent& event);
            bool removeEvent(size_t event_id);
            bool removeAllFreeEvents();

            void stopEvent(size_t event_id);
            void waitEvent(size_t event_id);
            void stopAllEvents();
            void waitAllEvents();

            bool setConditionByID(size_t event_id, const std::function<bool()>& condition);
            bool setEventByID(size_t event_id, const std::function<void(const std::atomic<bool>&)>& event);
            bool setDelayByID(size_t event_id, uint32_t delay_ms);
            bool setRepeatByID(size_t event_id, uint32_t repeat_count);
            bool setAllowedFailedEnabledByID(size_t event_id, bool enabled);

            bool exist(size_t event_id) const;
            const SubEvent& event(size_t event_id) const;

            constIter cbegin() const;
            constIter cend() const;
            size_t size() const;

            std::vector<size_t> eventIDList() const;

        private:
            std::mutex _mutex{};
            std::unordered_map<size_t, SubEvent> _event_map{};
        };

        class AbstractEvent {
        public:
            AbstractEvent(std::type_index type)
                : _type_hash(type.hash_code()) {}
            virtual ~AbstractEvent() = default;
            size_t hash() const { return _type_hash; }
        private:
            size_t _type_hash;
        };

        using Subscriber = std::function<void(const AbstractEvent&)>;
        using SubscriberMap = std::unordered_map<size_t, Subscriber>;
        using SubscriberID = size_t;

        class EventBus {
            struct Runner {
                size_t         type_index;
                SubscriberID   id;
                AbstractEvent* sender;
                size_t         priority;
            };
        public:
            static EventBus& self();
            virtual ~EventBus();

            template <typename T>
            SubscriberID subscribe(const Subscriber& subscriber);
            template <typename T>
            SubscriberID subscribe(Subscriber&& subscriber);

            template <typename T>
            void unsubscribe(SubscriberID id);

            template <typename T>
            void publish(SubscriberID id, std::unique_ptr<AbstractEvent> event, size_t priority = 0);
            template <typename T>
            void publish(SubscriberID id, AbstractEvent* event, size_t priority = 0);
            template <typename T>
            void publish(std::unique_ptr<AbstractEvent> event, size_t priority = 0);
            template <typename T>
            void publish(AbstractEvent* event, size_t priority = 0);

            void pollEvents();
            void clear();
        protected:
            EventBus() : _th_id(std::this_thread::get_id()) {}
        private:
            std::unordered_map<size_t, SubscriberMap> _event_map;
            std::deque<Runner> _running_deque;
            std::unordered_set<std::unique_ptr<AbstractEvent>> _temp_mem;
            size_t _next_id{};
            std::thread::id _th_id{};
        };

        template<typename T>
        SubscriberID EventBus::subscribe(const Subscriber &subscriber) {
            _event_map[typeid(T).hash_code()].emplace(++_next_id, subscriber);
            return _next_id;
        }

        template<typename T>
        SubscriberID EventBus::subscribe(Subscriber &&subscriber) {
            _event_map[typeid(T).hash_code()].emplace(++_next_id, std::move(subscriber));
            return _next_id;
        }

        template<typename T>
        void EventBus::unsubscribe(SubscriberID id) {
            auto hash = typeid(T).hash_code();
            _event_map[hash];
            if (_event_map[hash].find(id) != _event_map[hash].end()) {
                _event_map[hash].erase(id);
            }
        }

        template<typename T>
        void EventBus::publish(SubscriberID id, std::unique_ptr<AbstractEvent> event, size_t priority) {
            auto hash = typeid(T).hash_code();
            _event_map[hash];
            if (_event_map[hash].find(id) != _event_map[hash].end()) {
                _running_deque.push_back({hash, id, event.get(), priority});
                _temp_mem.emplace(std::move(event));
            }
        }

        template<typename T>
        void EventBus::publish(SubscriberID id, AbstractEvent *event, size_t priority) {
            publish<T>(id, std::unique_ptr<AbstractEvent>(event), priority);
        }

        template<typename T>
        void EventBus::publish(std::unique_ptr<AbstractEvent> event, size_t priority) {
            auto hash = typeid(T).hash_code();
            _event_map[hash];
            for (auto& ev : _event_map[hash]) {
                _running_deque.push_back({hash, ev.first, event.get(), priority});
            }
            _temp_mem.emplace(std::move(event));
        }

        template<typename T>
        void EventBus::publish(AbstractEvent *event, size_t priority) {
            publish<T>(std::unique_ptr<AbstractEvent>(event), priority);
        }
    }
}


#endif //TINY_CPP_EVENTS_HPP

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