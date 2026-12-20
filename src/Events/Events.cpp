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

#include "Events.hpp"
#include <stdexcept>

namespace Tiny {
    EV::SubEvent::SubEvent(uint32_t id, std::string name,
                 const std::function<bool()> &condition, const std::function<void(const std::atomic<bool>&)> &event)
                     : _id(id), _name(std::move(name)), _event(event), _condition(condition) {}

    EV::SubEvent::SubEvent(uint32_t id, std::string name, const std::function<void(const std::atomic<bool> &)> &event)
                : _id(id), _name(std::move(name)), _event(event) {}

    EV::SubEvent::SubEvent(uint32_t id, std::string name)
                : _id(id), _name(std::move(name)) {}

    EV::SubEvent::SubEvent(const EV::SubEvent & event)
           : _id(event._id), _name(event._name), _event(event._event), _condition(event._condition),
             _delay(event._delay.load()), _exec_count(event._exec_count.load()) {}

    EV::SubEvent &EV::SubEvent::operator=(const EV::SubEvent &event) {
        if (this != &event) {
            stop();
            this->_needs_destroy.store(true);
            if (this->_thread.joinable()) this->_thread.join();
            this->_needs_destroy.store(false);
            this->_id = event._id;
            this->_name = event._name;
            this->_event = event._event;
            this->_condition = event._condition;
            this->_delay.store(event._delay.load());
            this->_now_cnt.store(0);
            this->_is_load_event.store(false);
            this->_exec_count.store(0);
            this->_is_running.store(false);
        }
        return *this;
    }

    EV::SubEvent::~SubEvent() {
        stop();
        _needs_destroy.store(true);
        if (_thread.joinable()) {
            _thread.join();
        }
    }

    void EV::SubEvent::setID(uint32_t id) {
        _id = id;
    }

    void EV::SubEvent::setName(const std::string &name) {
        _name = name;
    }

    void EV::SubEvent::setDelayMS(uint32_t delay) {
        _delay.store(delay);
    }

    void EV::SubEvent::setRepeatCount(uint32_t count) {
        _exec_count.store(count);
    }

    void EV::SubEvent::setCondition(const std::function<bool()> &condition) {
        std::lock_guard<std::mutex> lock_guard{_sh_mutex};
        _condition = condition;
    }

    void EV::SubEvent::setAllowedFailedEnabled(bool enabled) {
        _allowed_failed.store(enabled);
    }

    void EV::SubEvent::setEvent(const std::function<void(const std::atomic<bool>&)> &callback) {
        std::lock_guard<std::mutex> lock_guard{_sh_mutex};
        _event = callback;
    }

    uint32_t EV::SubEvent::eventID() const {
        return _id;
    }

    const std::string & EV::SubEvent::eventName() const {
        return _name;
    }

    uint32_t EV::SubEvent::eventDelayMS() const {
        return _delay.load();
    }

    uint32_t EV::SubEvent::eventRepeatCount() const {
        return _exec_count.load();
    }

    uint32_t EV::SubEvent::executionCount() const {
        return _allowed_failed.load() ? _attempt_cnt.load() : _now_cnt.load();
    }

    bool EV::SubEvent::isRunning() const {
        return _is_running.load();
    }

    bool EV::SubEvent::hasEvent() const {
        return _event != nullptr;
    }

    bool EV::SubEvent::allowedFailedEnabled() const {
        return _allowed_failed.load();
    }

    void EV::SubEvent::run() {
        if (_is_running.load() || !hasEvent()) return;
        {
            std::unique_lock<std::mutex> lock(_mutex);
            _now_cnt.store(0);
            _attempt_cnt.store(0);
            _is_running.store(true);
            _run_var.notify_all();
        }
        if (!_is_load_event.load()) {
            _thread = std::thread(&SubEvent::loop, this);
            _is_load_event.store(true);
        }
    }

    void EV::SubEvent::stop() {
        _con_var.notify_all();
        _run_var.notify_all();
        {
            std::unique_lock<std::mutex> lock(_mutex);
            _is_running.store(false);
        }
    }

    void EV::SubEvent::loop() {
        while (true) {
            _check_running_var.notify_all();
            {
                std::unique_lock<std::mutex> lock(_mutex);
                _run_var.wait(lock, [this] {
                    return _is_running.load() || _needs_destroy.load();
                });
                if (_needs_destroy.load()) {
                    _is_load_event.store(false);
                    break;
                }
            }


            while (_is_running.load()) {
                std::function<bool()> copied_cond;
                std::function<void(const std::atomic<bool>&)> copied_event;
                {
                    std::lock_guard<std::mutex> lock_guard(_sh_mutex);
                    copied_cond = _condition;
                    copied_event = _event;
                }
                if (!copied_event) {
                    _is_running.store(false);
                    break;
                }
                size_t cycle_cnt = _exec_count.load();
                if (cycle_cnt > 0) {
                    bool cond = _allowed_failed.load() ? _attempt_cnt.load() >= cycle_cnt : _now_cnt.load() >= cycle_cnt;
                    if (cond) {
                        _is_running.store(false);
                        break;
                    }
                }
                try {
                    if (!copied_cond || copied_cond()) {
                        copied_event(_is_running);
                        _now_cnt.fetch_add(1);
                    }
                    _attempt_cnt.fetch_add(1);
                } catch (const std::exception &e) {
                    _is_running.store(false);
                }
                std::unique_lock<std::mutex> lock(_mutex);
                _con_var.wait_for(lock, std::chrono::milliseconds(_delay.load()));
            }
        }
    }

    EV::SubEventsMap::SubEventsMap() = default;

    EV::SubEventsMap::~SubEventsMap() = default;

    bool EV::SubEventsMap::execEvent(const EV::SubEvent &event) {
        if (exist(event.eventID())) return false;
        _event_map.emplace(event.eventID(), event);
        if (_event_map.at(event.eventID()).isRunning()) return false;
        _event_map.at(event.eventID()).run();
        return true;
    }

    bool EV::SubEventsMap::execEvent(size_t event_id) {
        if (!exist(event_id)) return false;
        _event_map.at(event_id).run();
        return true;
    }

    bool EV::SubEventsMap::addEvent(const EV::SubEvent &event) {
        if (exist(event.eventID())) return false;
        _event_map.emplace(event.eventID(), event);
        return true;
    }

    bool EV::SubEventsMap::removeEvent(size_t event_id) {
        if (!exist(event_id)) return false;
        waitEvent(event_id);
        _event_map.erase(event_id);
        return true;
    }

    bool EV::SubEventsMap::removeAllFreeEvents() {
        std::vector<size_t> rm_event_ids;
        for (auto& ev : _event_map) {
            if (!ev.second.isRunning()) {
                rm_event_ids.push_back(ev.first);
            }
        }
        for (auto& id : rm_event_ids) {
            _event_map.erase(id);
        }
        return true;
    }

    void EV::SubEventsMap::stopEvent(size_t event_id) {
        if (!exist(event_id)) return;
        _event_map.at(event_id).stop();
    }

    void EV::SubEventsMap::waitEvent(size_t event_id) {
        if (!exist(event_id)) return;
        if (_event_map.at(event_id).isRunning()) {
            std::unique_lock<std::mutex> lock(_event_map.at(event_id)._sh_mutex);
            _event_map.at(event_id)._check_running_var.wait(lock, [this, event_id] {
                return !_event_map.at(event_id).isRunning();
            });
        }
    }

    void EV::SubEventsMap::stopAllEvents() {
        for (auto& ev : _event_map) {
            if (ev.second.isRunning()) ev.second.stop();
        }
    }

    void EV::SubEventsMap::waitAllEvents() {
        for (auto& ev : _event_map) {
            if (ev.second.isRunning()) {
                std::unique_lock<std::mutex> lock(ev.second._sh_mutex);
                ev.second._check_running_var.wait(lock, [&ev] {
                    return !ev.second.isRunning();
                });
            }
        }
    }

    bool EV::SubEventsMap::setConditionByID(size_t event_id, const std::function<bool()> &condition) {
        if (!exist(event_id)) return false;
        _event_map.at(event_id).setCondition(condition);
        return true;
    }

    bool EV::SubEventsMap::setEventByID(size_t event_id, const std::function<void(const std::atomic<bool> &)> &event) {
        if (!exist(event_id)) return false;
        _event_map.at(event_id).setEvent(event);
        return true;
    }

    bool EV::SubEventsMap::setDelayByID(size_t event_id, uint32_t delay_ms) {
        if (!exist(event_id)) return false;
        _event_map.at(event_id).setDelayMS(delay_ms);
        return true;
    }

    bool EV::SubEventsMap::setRepeatByID(size_t event_id, uint32_t repeat_count) {
        if (!exist(event_id)) return false;
        _event_map.at(event_id).setRepeatCount(repeat_count);
        return true;
    }

    bool EV::SubEventsMap::setAllowedFailedEnabledByID(size_t event_id, bool enabled) {
        if (!exist(event_id)) return false;
        _event_map.at(event_id).setAllowedFailedEnabled(enabled);
        return true;
    }

    bool EV::SubEventsMap::exist(size_t event_id) const {
        return _event_map.find(event_id) != _event_map.end();
    }

    const EV::SubEvent & EV::SubEventsMap::event(size_t event_id) const {
        if (exist(event_id)) return _event_map.at(event_id);
        throw std::out_of_range("Tiny::EV::EventsMap: The specified event id is not found!");
    }

    EV::SubEventsMap::constIter EV::SubEventsMap::cbegin() const {
        return _event_map.cbegin();
    }

    EV::SubEventsMap::constIter EV::SubEventsMap::cend() const {
        return _event_map.cend();
    }

    size_t EV::SubEventsMap::size() const {
        return _event_map.size();
    }

    std::vector<size_t> EV::SubEventsMap::eventIDList() const {
        std::vector<size_t> event_ids;
        event_ids.reserve(_event_map.size());
        for (auto& ev : _event_map) {
            event_ids.push_back(ev.first);
        }
        return event_ids;
    }
    
    EV::EventBus& EV::EventBus::self() {
        static EventBus _instance;
        return _instance;
    }

    EV::EventBus::~EventBus() {
        _temp_mem.clear();
        _running_deque.clear();
        _event_map.clear();
    }

    void EV::EventBus::pollEvents() {
        if (std::this_thread::get_id() != _th_id) {
            throw std::runtime_error("Tiny::EV::EventBus::pollEvents(): Eventbus can not used by another thread!");
        }
        if (_running_deque.empty()) return;
        std::sort(_running_deque.begin(), _running_deque.end(), [](const Runner& a, const Runner& b) {
            return a.priority > b.priority;
        });

        for (auto& runner : _running_deque) {
            if (_event_map[runner.type_index].find(runner.id) != _event_map[runner.type_index].end()) {
                if (_event_map[runner.type_index][runner.id]) _event_map[runner.type_index][runner.id](*runner.sender);
            }
        }
        
        _running_deque.clear();
        _temp_mem.clear();
    }

    void EV::EventBus::clear() {
        _event_map.clear();
    }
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