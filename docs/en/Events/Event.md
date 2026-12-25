# Events Module

Namespace: `Tiny::EV`

---

## Table of Contents

1. [Module Overview](#1-module-overview)
2. [Header File](#2-header-file)
3. [SubEvent Class](#3-subevent-class)
4. [SubEventsMap Class](#4-subeventsmap-class)
5. [EventBus Class](#5-eventbus-class)
6. [Usage Examples](#6-usage-examples)
7. [Notes](#7-notes)

---

## 1. Module Overview

The `Events` module provides two independent event systems:

- **SubEvent/SubEventsMap**: Lightweight scheduled event management with conditional triggering, timed delays, repeat execution, and thread-based event loops.
- **EventBus**: A pub/sub event bus supporting type-based subscriptions, priority ordering, and decoupled publish/subscribe workflows.

---

## 2. Header File

```cpp
// CMake method
#include <Tiny/Events/Events.hpp>
// Direct source copy method
#include "Events/Events.hpp"
```

**p.s: On other Unix systems, when compiling a single file, you may still need to manually include the `pthread` static library.**

---

## 3. SubEvent Class

### 3.1 Class Overview

The `SubEvent` class provides asynchronous scheduled event management, supporting conditional triggering, timed delays, and repeat execution count control. It uses an independent thread internally to execute the event loop, suitable for scheduled tasks, background processing, and other scenarios.

### Core Features

- **Conditional Triggering**: Supports custom condition functions that execute only when conditions are met
- **Timed Execution**: Configurable execution interval (milliseconds)
- **Repeat Control**: Supports setting execution count, 0 means infinite loop
- **Thread Safety**: Uses atomic variables to control running state
- **Exception Handling**: Automatically catches and reports exceptions in callbacks

### 3.2 Constructors

#### 3.2.1 Constructor with Condition

```cpp
SubEvent(uint32_t id, std::string name,
         const std::function<bool()>& condition,
         const std::function<void(const std::atomic<bool>&)>& event);
```

| Parameter | Type | Description | Nullable |
|-----------|------|-------------|----------|
| `id` | `uint32_t` | Unique event identifier | No |
| `name` | `std::string` | Event name | No (can be empty string) |
| `condition` | `std::function<bool()>` | Execution condition callback | Yes |
| `event` | `std::function<void(const std::atomic<bool>&)>` | Event execution callback | Yes |

**Description**: The `event` callback is executed when `condition` returns `true`.

#### 3.2.2 Constructor without Condition

```cpp
SubEvent(uint32_t id, std::string name,
         const std::function<void(const std::atomic<bool>&)>& event);
```

| Parameter | Type | Description | Nullable |
|-----------|------|-------------|----------|
| `id` | `uint32_t` | Unique event identifier | No |
| `name` | `std::string` | Event name | No |
| `event` | `std::function<void(const std::atomic<bool>&)>` | Event execution callback | Yes |

**Description**: Condition defaults to `[] { return true; }`, meaning always execute.

#### 3.2.3 Empty SubEvent Constructor

```cpp
SubEvent(uint32_t id, std::string name);
```

| Parameter | Type | Description | Nullable |
|-----------|------|-------------|----------|
| `id` | `uint32_t` | Unique event identifier | No |
| `name` | `std::string` | Event name | No |

**Description**: Only sets ID and name, `setCondition()` and `setEvent()` must be called later to set callbacks.

#### 3.2.4 Copy Constructor

```cpp
SubEvent(const SubEvent& other);
```

**Description**: Copies all properties of the source object, but resets the execution counter, does not copy thread state.

### 3.3 Destructor

```cpp
virtual ~SubEvent();
```

**Behavior**:
- Automatically calls `stop()` to stop the event
- Waits for the event thread to finish (join)
- Releases thread resources

### 3.4 Assignment Operator

```cpp
SubEvent& operator=(const SubEvent& other);
```

**Behavior**:
1. First stops the current event (if running)
2. Copies all properties of the source object
3. Resets the execution counter
4. Does not copy thread state

**Return Value**: Reference to self

### 3.5 Member Functions

#### Setter Functions

##### setID

```cpp
void setID(uint32_t id);
```
- **Function**: Set event ID
- **Parameter**: `id` - New identifier
- **Return Value**: None

##### setName

```cpp
void setName(const std::string& name);
```
- **Function**: Set event name
- **Parameter**: `name` - New name
- **Return Value**: None

##### setDelayMS

```cpp
void setDelayMS(uint32_t delay);
```
- **Function**: Set event execution interval (milliseconds)
- **Parameter**: `delay` - Delay time in milliseconds, default 1000ms
- **Return Value**: None
- **Notes**: Modifications take effect immediately while event is running

##### setRepeatCount

```cpp
void setRepeatCount(uint32_t count);
```
- **Function**: Set repeat execution count
- **Parameter**: `count` - Execution count, 0 means infinite loop
- **Return Value**: None
- **Default Value**: 1 (execute once)

##### setCondition

```cpp
void setCondition(const std::function<bool()>& condition);
```
- **Function**: Set execution condition
- **Parameter**: `condition` - Callback function returning bool
- **Return Value**: None
- **Default Condition**: `[] { return true; }`

##### setAllowedFailedEnabled

```cpp
void setAllowedFailedEnabled(bool enabled);
```
- **Function**: Set whether failed executions are allowed
- **Parameter**: `enabled` - `true` to allow failed executions, `false` to stop on failure
- **Return Value**: None
- **Default Value**: `true` (failed executions are allowed by default)

##### setEvent

```cpp
void setEvent(const std::function<void(const std::atomic<bool>&)>& callback);
```
- **Function**: Set event callback function
- **Parameter**: `callback` - Event execution body, receives running state reference
- **Return Value**: None

#### Query Functions

##### eventID

```cpp
uint32_t eventID() const;
```
- **Function**: Get event ID
- **Return Value**: Event identifier

##### eventName

```cpp
const std::string& eventName() const;
```
- **Function**: Get event name
- **Return Value**: Constant reference to event name

##### eventDelayMS

```cpp
uint32_t eventDelayMS() const;
```
- **Function**: Get execution delay
- **Return Value**: Delay in milliseconds

##### eventRepeatCount

```cpp
uint32_t eventRepeatCount() const;
```
- **Function**: Get set repeat count
- **Return Value**: Repeat count (0 means infinite)

##### executionCount

```cpp
uint32_t executionCount() const;
```
- **Function**: Get the number of times the event has been executed
- **Return Value**: Execution count

##### allowedFailedEnabled

```cpp
bool allowedFailedEnabled() const;
```
- **Function**: Check if failed executions are allowed
- **Return Value**: `true` means failed executions are allowed

##### isRunning

```cpp
bool isRunning() const;
```
- **Function**: Check if event is running
- **Return Value**: `true` means running

##### hasEvent

```cpp
bool hasEvent() const;
```
- **Function**: Check if event callback is set
- **Return Value**: `true` means callback is set

#### Control Functions

##### run

```cpp
void run();
```
- **Function**: Start event execution
- **Return Value**: None
- **Constraints**:
  - Does nothing if event is already running
  - Does nothing if event callback is not set
  - Creates background thread on first call
  - Repeated calls wake waiting threads

**Execution Flow**:
1. Check if already running, return if true
2. Check if event callback exists, return if not
3. Create background thread
4. Loop execution in thread:
   - Check stop flag
   - Check execution condition (if set)
   - Execute event callback
   - Wait for delay time
   - Check repeat count

##### stop

```cpp
void stop();
```
- **Function**: Stop event execution
- **Return Value**: None
- **Notes**: Does not immediately terminate thread, only sets stop flag, event exits on next loop check

---

## 4. SubEventsMap Class

The `SubEventsMap` class manages multiple `SubEvent` objects by their IDs.

### 4.1 Type Definitions

```cpp
using constIter = std::unordered_map<size_t, SubEvent>::const_iterator;
```

### 4.2 Constructors and Destructor

```cpp
SubEventsMap();
~SubEventsMap();
```

**Destructor Behavior**:
- `~SubEventsMap()` is the default implementation and **no longer** calls `waitAllEvents()` automatically. Call `stopAllEvents()` / `waitAllEvents()` explicitly before destruction to safely wait for all sub-events.

### 4.3 Event Management

#### execEvent

```cpp
bool execEvent(const SubEvent& event);
bool execEvent(size_t event_id);
```
- **Function**: Add and run an event, or run an existing event by ID
- **Return Value**: `true` means success

#### addEvent

```cpp
bool addEvent(const SubEvent& event);
```
- **Function**: Add an event without running it
- **Return Value**: `true` means success (ID not duplicate)

#### removeEvent

```cpp
bool removeEvent(size_t event_id);
```
- **Function**: Stop and remove an event by ID
- **Return Value**: `true` means success

#### removeAllFreeEvents

```cpp
bool removeAllFreeEvents();
```
- **Function**: Remove all events that are not currently running
- **Return Value**: `true`

### 4.4 Control Functions

#### stopEvent

```cpp
void stopEvent(size_t event_id);
```
- **Function**: Stop a running event by ID

#### waitEvent

```cpp
void waitEvent(size_t event_id);
```
- **Function**: Wait for the specified event to finish (if running, blocks on a condition variable until it exits; does not set the stop flag)

#### stopAllEvents

```cpp
void stopAllEvents();
```
- **Function**: Stop all currently running events in the map (only running ones are stopped; idle events are unaffected)

#### waitAllEvents

```cpp
void waitAllEvents();
```
- **Function**: Wait for all currently running events to finish (blocks on a condition variable; does not set the stop flag)

### 4.5 Setter Functions

#### setConditionByID

```cpp
bool setConditionByID(size_t event_id, const std::function<bool()>& condition);
```

#### setEventByID

```cpp
bool setEventByID(size_t event_id, const std::function<void(const std::atomic<bool>&)>& event);
```

#### setDelayByID

```cpp
bool setDelayByID(size_t event_id, uint32_t delay_ms);
```

#### setRepeatByID

```cpp
bool setRepeatByID(size_t event_id, uint32_t repeat_count);
```

#### setAllowedFailedEnabledByID

```cpp
bool setAllowedFailedEnabledByID(size_t event_id, bool enabled);
```

- **Function**: Modify event properties by ID
- **Return Value**: `true` means the event exists and was updated

### 4.6 Query Functions

#### exist

```cpp
bool exist(size_t event_id) const;
```
- **Function**: Check if an event ID exists
- **Return Value**: `true` means exists

#### event

```cpp
const SubEvent& event(size_t event_id) const;
```
- **Function**: Get event by ID
- **Return Value**: SubEvent reference
- **Exception**: Throws if ID does not exist

#### size

```cpp
size_t size() const;
```
- **Function**: Get number of events in the map

#### eventIDList

```cpp
std::vector<size_t> eventIDList() const;
```
- **Function**: Get a list of all event IDs

### 4.7 Iterators

```cpp
constIter cbegin() const;
constIter cend() const;
```
- **Function**: Constant iterators over the event map

---

## 5. EventBus Class

The `EventBus` is a lightweight pub/sub event bus that enables decoupled communication between components. Subscribers register interest in specific event types (via template type parameter), and publishers dispatch events that are delivered to all matching subscribers.

### 5.1 Type Definitions

```cpp
using Subscriber = std::function<void(const AbstractEvent&)>;
using SubscriberMap = std::unordered_map<size_t, Subscriber>;
using SubscriberID = size_t;
```

### 5.2 AbstractEvent Class

```cpp
class AbstractEvent {
public:
    AbstractEvent(std::type_index type);
    virtual ~AbstractEvent() = default;
    size_t hash() const;
private:
    size_t _type_hash;
};
```

`AbstractEvent` is the base class for all events published through `EventBus`. It stores a hash of the event type (`typeid(T).hash_code()`) used internally to route events to the correct subscribers.

**Typical usage**: Derive your own event types from `AbstractEvent`, passing `typeid` to the base constructor:

```cpp
struct MyEvent : public Tiny::EV::AbstractEvent {
    int value;
    std::string message;
    MyEvent() : AbstractEvent(typeid(MyEvent)) {}
};
```

### 5.3 EventBus API

#### Singleton Access

```cpp
static EventBus& self();
```
- **Function**: Get the global `EventBus` singleton instance
- **Return Value**: Reference to the singleton

#### Destructor

```cpp
virtual ~EventBus();
```

#### subscribe

```cpp
template <typename T>
SubscriberID subscribe(const Subscriber& subscriber);

template <typename T>
SubscriberID subscribe(Subscriber&& subscriber);
```

- **Function**: Register a subscriber for event type `T`
- **Template Parameter**: `T` - The event type to subscribe to (must derive from `AbstractEvent`)
- **Parameter**: `subscriber` - Callable invoked when an event of type `T` is published
- **Return Value**: A `SubscriberID` that can be used later to unsubscribe

#### unsubscribe

```cpp
template <typename T>
void unsubscribe(SubscriberID id);
```

- **Function**: Remove a previously registered subscriber for event type `T`
- **Template Parameter**: `T` - The event type
- **Parameter**: `id` - The `SubscriberID` returned from `subscribe`

#### publish

`publish()` provides two pairs of overloads: one accepting `std::unique_ptr<AbstractEvent>` (recommended — the bus takes ownership of the event object) and one accepting a raw pointer `AbstractEvent*` (kept for backward compatibility; it internally delegates to `unique_ptr`, transferring ownership on call).

```cpp
template <typename T>
void publish(std::unique_ptr<AbstractEvent> event, size_t priority = 0);

template <typename T>
void publish(AbstractEvent *event, size_t priority = 0);

template <typename T>
void publish(SubscriberID id, std::unique_ptr<AbstractEvent> event, size_t priority = 0);

template <typename T>
void publish(SubscriberID id, AbstractEvent *event, size_t priority = 0);
```

- **Function**: Publish an event to subscribers of type `T`
- **Template Parameter**: `T` - The event type (used to look up subscribers)
- **Parameters**:
  - `event` - The event object. When passed as `unique_ptr`, the bus takes ownership and releases it after `pollEvents()` dispatches; when passed as a raw pointer, ownership is likewise transferred to the bus — do not release or touch the object afterwards.
  - `id` (targeted overload) - Deliver only to a specific subscriber by ID
  - `priority` - Execution priority (higher values run first, sorted descending)
- **Return Value**: None

**Priority ordering**: All queued events are sorted by `priority` (descending) at `pollEvents()` time, rather than on every publish.

**Usage**:
```cpp
// Recommended: unique_ptr — the bus owns the event and frees it after dispatch
EventBus::self().publish<MyEvent>(
    std::make_unique<MyEvent>(42, "Hello EventBus"), 10  // high priority
);

// Legacy: raw-pointer overload (ownership transfers to the bus; do not delete)
EventBus::self().publish<MyEvent>(new MyEvent(0, "legacy"), 0);

EventBus::self().pollEvents();
```

#### pollEvents

```cpp
void pollEvents();
```

- **Function**: Dispatch all queued events to their subscribers
- **Note**: Call this regularly from your main loop to process published events.

#### clear

```cpp
void clear();
```

- **Function**: Remove all registered subscribers and clear the event queue

#### Runner internal struct

```cpp
struct Runner {
    size_t         type_index;   // Event type hash
    SubscriberID   id;          // Subscriber ID
    AbstractEvent* sender;      // Event object pointer
    size_t         priority;    // Priority (larger = earlier)
};
```

### 5.4 Event Bus Usage Example

```cpp
#include "Events/Events.hpp"
#include <iostream>

// Define custom events
struct LoginEvent : public Tiny::EV::AbstractEvent {
    std::string username;
    LoginEvent() : AbstractEvent(typeid(LoginEvent)) {}
};

struct LogoutEvent : public Tiny::EV::AbstractEvent {
    LogoutEvent() : AbstractEvent(typeid(LogoutEvent)) {}
};

int main() {
    using namespace Tiny::EV;

    // Get singleton
    auto& bus = EventBus::self();

    // Subscribe to LoginEvent
    SubscriberID loginSub = bus.subscribe<LoginEvent>([](const AbstractEvent& e) {
        // Cast to concrete event type
        auto& evt = static_cast<const LoginEvent&>(e);
        std::cout << "User logged in: " << evt.username << std::endl;
    });

    // Subscribe with priority (runs before default-priority subscribers)
    bus.subscribe<LoginEvent>([](const AbstractEvent& e) {
        std::cout << "[High priority] Processing login..." << std::endl;
    });

    // Publish an event
    LoginEvent login;
    login.username = "Alice";
    bus.publish<LoginEvent>(&login);

    // Dispatch queued events
    bus.pollEvents();

    // Unsubscribe
    bus.unsubscribe<LoginEvent>(loginSub);

    // Clear all subscribers
    bus.clear();

    return 0;
}
```

**Workflow**:
1. Derive custom event types from `AbstractEvent`, passing `typeid(YourType)` to the base constructor.
2. Call `EventBus::self()` to obtain the global singleton.
3. Use `subscribe<T>(...)` to register handlers for a specific event type. Save the returned `SubscriberID` if you may want to unsubscribe later.
4. Use `publish<T>(&event, priority)` to dispatch events. Events are queued and sorted by priority (higher first).
5. Call `pollEvents()` from your main loop to actually deliver events to subscribers.
6. Use `unsubscribe<T>(id)` to remove a specific subscriber, or `clear()` to wipe everything.

**Priority ordering**: `publish` places the event into a run queue sorted by descending priority. Subscribers with higher priority values execute first when `pollEvents()` is called.

---

## 6. Usage Examples

### 6.1 Basic Timer (SubEvent)

```cpp
#include "Events/Events.hpp"
#include <iostream>

int main() {
    // Create timer event (execute once per second, 5 times total)
    Tiny::EV::SubEvent timer(1, "Timer",
        [] { return true; },  // Condition: always execute
        [](const std::atomic<bool>& running) {
            if (running) {
                std::cout << "Timer tick!" << std::endl;
            }
        }
    );
    
    timer.setDelayMS(1000);  // 1 second interval
    timer.setRepeatCount(5); // Execute 5 times
    timer.run();
    
    // Wait for event completion
    std::this_thread::sleep_for(std::chrono::seconds(6));
    
    return 0;
}
```

### 6.2 Conditional SubEvent

```cpp
#include "Events/Events.hpp"
#include <iostream>
#include <atomic>

std::atomic<bool> shouldRun{false};

int main() {
    Tiny::EV::SubEvent conditionalEvent(2, "Conditional",
        [] { return shouldRun.load(); },  // Condition: shouldRun is true
        [](const std::atomic<bool>& running) {
            std::cout << "Condition met, executing!" << std::endl;
        }
    );
    
    conditionalEvent.setDelayMS(500);
    conditionalEvent.setRepeatCount(0);  // Infinite loop
    conditionalEvent.run();
    
    // Enable condition after 3 seconds
    std::this_thread::sleep_for(std::chrono::seconds(3));
    shouldRun = true;
    
    // Run for another 5 seconds
    std::this_thread::sleep_for(std::chrono::seconds(5));
    conditionalEvent.stop();
    
    return 0;
}
```

### 6.3 Delayed Initialization (SubEvent)

```cpp
#include "Events/Events.hpp"
#include <iostream>

int main() {
    // Create empty event first
    Tiny::EV::SubEvent delayedEvent(3, "Delayed");
    
    // Set callback later
    int counter = 0;
    delayedEvent.setCondition([&counter] { return counter < 10; });
    delayedEvent.setEvent([&counter](const std::atomic<bool>& running) {
        if (running) {
            std::cout << "Count: " << ++counter << std::endl;
        }
    });
    
    delayedEvent.setDelayMS(100);
    delayedEvent.run();
    
    // Wait for completion
    while (delayedEvent.isRunning()) {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    
    return 0;
}
```

### 6.4 Multiple Event Management (SubEventsMap)

```cpp
#include "Events/Events.hpp"
#include <iostream>

int main() {
    Tiny::EV::SubEventsMap manager;
    
    // Add multiple timers
    for (int i = 0; i < 3; ++i) {
        Tiny::EV::SubEvent evt(i, "Timer" + std::to_string(i));
        evt.setDelayMS(1000 * (i + 1));
        evt.setRepeatCount(3);
        evt.setEvent([i](const std::atomic<bool>&) {
            std::cout << "Event " << i << " triggered!" << std::endl;
        });
        manager.execEvent(evt);
    }
    
    // Wait for all events to complete
    std::this_thread::sleep_for(std::chrono::seconds(10));
    
    manager.waitAllEvents();
    
    return 0;
}
```

---

## 7. Notes

### 7.1 Thread Safety

- `SubEvent` class member functions are not thread-safe
- Do not modify event properties in the event callback
- Use atomic variables or mutexes to protect shared data

### 7.2 Exception Handling

Exceptions in event callbacks are caught and output to stderr:

```cpp
Tiny::EV::SubEvent event(1, "Test", [](const std::atomic<bool>&) {
    throw std::runtime_error("Error!");
});
// Output: "Tiny::SubEvent: An error has occurred: Error!"
```

### 7.3 Stopping Events

- `stop()` only sets the stop flag, does not forcefully terminate the thread
- Event exits on next loop check
- If event is executing callback, waits for callback completion

### 7.4 Resource Management

- Destructor automatically calls `stop()` and waits for thread completion
- Avoid destroying event objects while event is running
- When using smart pointers to manage event objects, ensure sufficient lifetime

### 7.5 Delay Settings

- `setDelayMS()` can be modified while event is running
- Changes take effect on next wait
- Minimum delay is affected by system scheduling, should not be set too small (< 10ms)

### 7.6 EventBus Ownership

- `EventBus::publish` accepts either `std::unique_ptr<AbstractEvent>` or a raw pointer. On call, the bus takes ownership of the event object and releases it uniformly after `pollEvents()` dispatches.
- When using the raw-pointer overload, ownership transfers to the bus — do not manually `delete` the object afterwards, and do not keep accessing it.
- `pollEvents()` must be called from the thread that initialized the bus to deliver queued events; `publish` alone only queues them.
- `clear()` releases all pending queued event objects; do not access already-published event pointers afterwards.
- Priority values are compared with `>` (higher first), and sorting is performed once at `pollEvents()` time.
