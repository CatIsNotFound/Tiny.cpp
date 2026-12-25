# Events 模块

命名空间: `Tiny::EV`

---

## 目录

1. [模块简介](#1-模块简介)
2. [头文件](#2-头文件)
3. [SubEvent 类](#3-subevent-类)
4. [SubEventsMap 类](#4-subeventsmap-类)
5. [AbstractEvent 基类](#5-abstractevent-基类)
6. [类型别名](#6-类型别名)
7. [EventBus 类](#7-eventbus-类)
8. [使用示例](#8-使用示例)
9. [注意事项](#9-注意事项)

---

## 1. 模块简介

`Events` 模块提供两套事件系统：

- **SubEvent / SubEventsMap**: 异步子事件管理，支持条件触发、定时延迟、重复执行次数控制，内部使用独立线程执行事件循环
- **EventBus**: 基于类型的事件总线，支持发布/订阅模式、优先级排序、动态创建事件类型

### 核心特性

- **SubEvent**: 条件触发、定时执行、重复控制、线程安全
- **SubEventsMap**: 通过 ID 批量管理多个 SubEvent
- **EventBus**: 模板化类型匹配、优先级调度、轮询驱动

---

## 2. 头文件

```cpp
// CMake 方式
#include <Tiny/Events/Events.hpp>
// 直接复制源代码方式
#include "Events/Events.hpp"
```

**p.s: 在其它 Unix 系统下，仅编译单文件下，可能仍需要手动包含 `pthread` 静态库。**

---

## 3. SubEvent 类

### 3.1 类简介

`SubEvent` 类提供异步事件管理功能，支持条件触发、定时延迟、重复执行次数控制。内部使用独立线程执行事件循环，适用于定时任务、后台处理等场景。

### 3.2 构造函数

#### 3.2.1 构造带条件的事件

```cpp
SubEvent(uint32_t id, std::string name,
         const std::function<bool()>& condition,
         const std::function<void(const std::atomic<bool>&)>& event);
```

| 参数 | 类型 | 说明 | 是否可为空 |
|------|------|------|------------|
| `id` | `uint32_t` | 事件唯一标识符 | 否 |
| `name` | `std::string` | 事件名称 | 否（可为空字符串） |
| `condition` | `std::function<bool()>` | 执行条件回调 | 是 |
| `event` | `std::function<void(const std::atomic<bool>&)>` | 事件执行回调 | 是 |

**说明**: 当 `condition` 返回 `true` 时执行 `event` 回调。

#### 3.2.2 构造无条件的事件

```cpp
SubEvent(uint32_t id, std::string name,
         const std::function<void(const std::atomic<bool>&)>& event);
```

| 参数 | 类型 | 说明 | 是否可为空 |
|------|------|------|------------|
| `id` | `uint32_t` | 事件唯一标识符 | 否 |
| `name` | `std::string` | 事件名称 | 否 |
| `event` | `std::function<void(const std::atomic<bool>&)>` | 事件执行回调 | 是 |

**说明**: 条件默认为 `[] { return true; }`，即始终执行。

#### 3.2.3 构造空事件

```cpp
SubEvent(uint32_t id, std::string name);
```

| 参数 | 类型 | 说明 | 是否可为空 |
|------|------|------|------------|
| `id` | `uint32_t` | 事件唯一标识符 | 否 |
| `name` | `std::string` | 事件名称 | 否 |

**说明**: 仅设置 ID 和名称，后续需调用 `setCondition()` 和 `setEvent()` 设置回调。

#### 3.2.4 拷贝构造函数

```cpp
SubEvent(const SubEvent& other);
```

**说明**: 复制源对象的所有属性，但重置执行计数器，不复制线程状态。

### 3.3 析构函数

```cpp
virtual ~SubEvent();
```

**行为**:
- 自动调用 `stop()` 停止事件
- 等待事件线程结束（join）
- 释放线程资源

### 3.4 赋值运算符

```cpp
SubEvent& operator=(const SubEvent& other);
```

**行为**:
1. 先停止当前事件（如果正在运行）
2. 复制源对象的所有属性
3. 重置执行计数器
4. 不复制线程状态

**返回值**: 自身引用

### 3.5 成员函数

#### 设置函数

##### setID

```cpp
void setID(uint32_t id);
```
- **功能**: 设置事件 ID
- **参数**: `id` - 新的标识符
- **返回值**: 无

##### setName

```cpp
void setName(const std::string& name);
```
- **功能**: 设置事件名称
- **参数**: `name` - 新的名称
- **返回值**: 无

##### setDelayMS

```cpp
void setDelayMS(uint32_t delay);
```
- **功能**: 设置事件执行间隔（毫秒）
- **参数**: `delay` - 延迟时间，单位毫秒，默认 1000ms
- **返回值**: 无
- **注意事项**: 事件运行中修改会立即生效

##### setRepeatCount

```cpp
void setRepeatCount(uint32_t count);
```
- **功能**: 设置重复执行次数
- **参数**: `count` - 执行次数，0 表示无限循环
- **返回值**: 无
- **默认值**: 1（执行一次）

##### setCondition

```cpp
void setCondition(const std::function<bool()>& condition);
```
- **功能**: 设置执行条件
- **参数**: `condition` - 返回 bool 的回调函数
- **返回值**: 无
- **默认条件**: `[] { return true; }`

##### setAllowedFailedEnabled

```cpp
void setAllowedFailedEnabled(bool enabled);
```
- **功能**: 设置是否允许失败的执行
- **参数**: `enabled` - `true` 表示允许失败，`false` 表示遇到失败时停止
- **返回值**: 无
- **默认值**: `true`（默认允许失败）

##### setEvent

```cpp
void setEvent(const std::function<void(const std::atomic<bool>&)>& callback);
```
- **功能**: 设置事件回调函数
- **参数**: `callback` - 事件执行体，接收运行状态引用
- **返回值**: 无

#### 查询函数

##### eventID

```cpp
uint32_t eventID() const;
```
- **功能**: 获取事件 ID
- **返回值**: 事件标识符

##### eventName

```cpp
const std::string& eventName() const;
```
- **功能**: 获取事件名称
- **返回值**: 事件名称的常量引用

##### eventDelayMS

```cpp
uint32_t eventDelayMS() const;
```
- **功能**: 获取执行延迟
- **返回值**: 延迟毫秒数

##### eventRepeatCount

```cpp
uint32_t eventRepeatCount() const;
```
- **功能**: 获取设置的重复次数
- **返回值**: 重复次数（0 表示无限）

##### executionCount

```cpp
uint32_t executionCount() const;
```
- **功能**: 获取事件已执行的次数
- **返回值**: 执行次数

##### allowedFailedEnabled

```cpp
bool allowedFailedEnabled() const;
```
- **功能**: 检查是否允许失败的执行
- **返回值**: `true` 表示允许失败

##### isRunning

```cpp
bool isRunning() const;
```
- **功能**: 检查事件是否正在运行
- **返回值**: `true` 表示运行中

##### hasEvent

```cpp
bool hasEvent() const;
```
- **功能**: 检查是否设置了事件回调
- **返回值**: `true` 表示已设置回调

#### 控制函数

##### run

```cpp
void run();
```
- **功能**: 启动事件执行
- **返回值**: 无
- **约束条件**:
  - 事件已在运行时不执行任何操作
  - 未设置事件回调时不执行
  - 首次调用创建后台线程
  - 重复调用唤醒等待中的线程

**执行流程**:
1. 检查是否已运行，是则返回
2. 检查是否有事件回调，否则返回
3. 创建后台线程
4. 在线程中循环执行：
   - 检查停止标志
   - 检查执行条件（如果设置）
   - 执行事件回调
   - 等待延迟时间
   - 检查重复次数

##### stop

```cpp
void stop();
```
- **功能**: 停止事件执行
- **返回值**: 无
- **注意事项**: 不会立即终止线程，只是设置停止标志，事件会在下一次循环时退出

---

## 4. SubEventsMap 类

`SubEventsMap` 类用于通过事件 ID 管理多个 `SubEvent` 对象。

### 4.1 类型定义

```cpp
using constIter = std::unordered_map<size_t, SubEvent>::const_iterator;
```

### 4.2 构造函数与析构函数

```cpp
SubEventsMap();
~SubEventsMap();
```

**析构函数行为**:
- `~SubEventsMap()` 为默认实现，不再自动调用 `waitAllEvents()`；析构前建议显式调用 `stopAllEvents()` / `waitAllEvents()` 以安全等待所有子事件结束。

### 4.3 事件管理

#### execEvent

```cpp
bool execEvent(const SubEvent& event);
bool execEvent(size_t event_id);
```
- **功能**: 添加并运行事件，或通过 ID 运行已有事件
- **返回值**: `true` 表示成功

#### addEvent

```cpp
bool addEvent(const SubEvent& event);
```
- **功能**: 添加事件但不运行
- **返回值**: `true` 表示成功（ID 不重复）

#### removeEvent

```cpp
bool removeEvent(size_t event_id);
```
- **功能**: 停止并移除指定 ID 的事件
- **返回值**: `true` 表示成功

#### removeAllFreeEvents

```cpp
bool removeAllFreeEvents();
```
- **功能**: 移除所有未在运行的事件
- **返回值**: `true`

### 4.4 控制函数

#### stopEvent

```cpp
void stopEvent(size_t event_id);
```
- **功能**: 停止指定 ID 的运行中事件

#### waitEvent

```cpp
void waitEvent(size_t event_id);
```
- **功能**: 等待指定事件结束（若正在运行，通过条件变量等待其退出，不主动设置停止标志）

#### stopAllEvents

```cpp
void stopAllEvents();
```
- **功能**: 停止映射中所有正在运行的事件（仅停止运行中的，未运行的不受影响）

#### waitAllEvents

```cpp
void waitAllEvents();
```
- **功能**: 等待所有正在运行的事件结束（通过条件变量等待，不主动设置停止标志）

### 4.5 设置函数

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

- **功能**: 通过 ID 修改事件属性
- **返回值**: `true` 表示事件存在并已更新

### 4.6 查询函数

#### exist

```cpp
bool exist(size_t event_id) const;
```
- **功能**: 检查事件 ID 是否存在
- **返回值**: `true` 表示存在

#### event

```cpp
const SubEvent& event(size_t event_id) const;
```
- **功能**: 通过 ID 获取事件
- **返回值**: 事件引用
- **异常**: ID 不存在时抛出异常

#### size

```cpp
size_t size() const;
```
- **功能**: 获取映射中事件数量

#### eventIDList

```cpp
std::vector<size_t> eventIDList() const;
```
- **功能**: 获取所有事件 ID 列表

### 4.7 迭代器

```cpp
constIter cbegin() const;
constIter cend() const;
```
- **功能**: 事件映射的常量迭代器

---

## 5. AbstractEvent 基类

### 5.1 类简介

`AbstractEvent` 是 EventBus 事件系统的基类。所有发布到 EventBus 的自定义事件类型都必须继承此类。它通过 `std::type_index` 在构造时计算类型哈希，用于 EventBus 内部基于类型的事件匹配。

### 5.2 类定义

```cpp
class AbstractEvent {
public:
    AbstractEvent(std::type_index type)
        : _type_hash(type.hash_code()) {}
    virtual ~AbstractEvent() = default;
    size_t hash() const { return _type_hash; }
private:
    size_t _type_hash;
};
```

### 5.3 成员说明

| 成员 | 类型 | 说明 |
|------|------|------|
| `AbstractEvent(std::type_index type)` | 构造函数 | 接收 `std::type_index`，自动计算类型哈希 |
| `virtual ~AbstractEvent()` | 虚析构函数 | 支持多态删除 |
| `hash()` | `size_t` | 返回类型哈希值 |

### 5.4 自定义事件示例

```cpp
#include <typeindex>

// 自定义事件类型
struct MyEvent : public Tiny::EV::AbstractEvent {
    int data;
    std::string message;

    MyEvent(int d, std::string msg)
        : Tiny::EV::AbstractEvent(std::type_index(typeid(MyEvent))),
          data(d), message(std::move(msg)) {}
};
```

**说明**: 构造时传入 `std::type_index(typeid(MyEvent))`，EventBus 将自动根据此哈希值匹配订阅者。

---

## 6. 类型别名

```cpp
using Subscriber    = std::function<void(const AbstractEvent&)>;
using SubscriberMap = std::unordered_map<size_t, Subscriber>;
using SubscriberID  = size_t;
```

| 别名 | 定义 | 说明 |
|------|------|------|
| `Subscriber` | `std::function<void(const AbstractEvent&)>` | 订阅者回调类型，接收 `AbstractEvent` 常量引用 |
| `SubscriberMap` | `std::unordered_map<size_t, Subscriber>` | 订阅者 ID 到回调的映射 |
| `SubscriberID` | `size_t` | 订阅者唯一标识符，由 EventBus 分配 |

---

## 7. EventBus 类

### 7.1 类简介

`EventBus` 是一个基于类型的事件总线，采用单例模式。它允许：

- 任意类型安全地订阅和发布事件（模板化类型匹配）
- 事件按优先级排序执行
- 轮询驱动（非阻塞）：调用 `pollEvents()` 时才实际分发

### 7.2 单例访问

```cpp
static EventBus& self();
```

- **功能**: 获取 EventBus 全局单例实例
- **返回值**: `EventBus` 的引用
- **注意**: EventBus 构造函数为 `protected`，只能通过 `self()` 访问

### 7.3 析构函数

```cpp
virtual ~EventBus();
```

### 7.4 订阅

```cpp
template <typename T>
SubscriberID subscribe(const Subscriber& subscriber);

template <typename T>
SubscriberID subscribe(Subscriber&& subscriber);
```

- **功能**: 订阅指定类型 `T` 的事件
- **模板参数**: `T` - 事件类型（必须继承自 `AbstractEvent`）
- **参数**: `subscriber` - 接收事件的回调函数
- **返回值**: 分配的 `SubscriberID`，用于后续取消订阅或定向发布

**使用示例**:
```cpp
using namespace Tiny::EV;

// 按 const& 方式订阅
auto id1 = EventBus::self().subscribe<MyEvent>(
    [](const AbstractEvent& event) {
        const MyEvent& e = static_cast<const MyEvent&>(event);
        std::cout << "收到事件: " << e.message << std::endl;
    }
);

// 按右值方式订阅
auto id2 = EventBus::self().subscribe<MyEvent>(
    [](const AbstractEvent& event) { /* ... */ }
);
```

### 7.5 取消订阅

```cpp
template <typename T>
void unsubscribe(SubscriberID id);
```

- **功能**: 取消指定类型 `T` 的特定订阅
- **模板参数**: `T` - 事件类型
- **参数**: `id` - 由 `subscribe()` 返回的订阅者 ID
- **说明**: 必须传入与订阅时相同的类型 `T`

**使用示例**:
```cpp
EventBus::self().unsubscribe<MyEvent>(id1);
```

### 7.6 发布事件

`publish()` 提供两组重载：一组接收 `std::unique_ptr<AbstractEvent>`（推荐，由 EventBus 接管事件对象所有权），一组接收裸指针 `AbstractEvent*`（向后兼容，内部转为 `unique_ptr` 委托，调用后即移交所有权）。

#### 发布给所有订阅者

```cpp
template <typename T>
void publish(std::unique_ptr<AbstractEvent> event, size_t priority = 0);

template <typename T>
void publish(AbstractEvent *event, size_t priority = 0);
```

- **功能**: 发布事件给类型 `T` 的所有订阅者
- **模板参数**: `T` - 事件类型
- **参数**:
  - `event` - 事件对象。传入 `unique_ptr` 时由 EventBus 接管所有权，将在 `pollEvents()` 分发后自动释放；传入裸指针时所有权同样移交 EventBus，调用后不应再手动释放该对象
  - `priority` - 优先级，值越大越先执行，默认 `0`

#### 发布给指定订阅者

```cpp
template <typename T>
void publish(SubscriberID id, std::unique_ptr<AbstractEvent> event, size_t priority = 0);

template <typename T>
void publish(SubscriberID id, AbstractEvent *event, size_t priority = 0);
```

- **功能**: 发布事件给指定 ID 的订阅者
- **模板参数**: `T` - 事件类型
- **参数**:
  - `id` - 目标订阅者 ID
  - `event` - 事件对象（所有权移交语义同上）
  - `priority` - 优先级，默认 `0`

**说明**: `publish()` 将事件加入内部队列，并不立即分发；优先级统一在 `pollEvents()` 时按降序排序执行。必须调用 `pollEvents()` 才会实际执行回调。

**使用示例**:
```cpp
// 推荐：使用 unique_ptr，由 EventBus 接管所有权
EventBus::self().publish<MyEvent>(
    std::make_unique<MyEvent>(42, "Hello EventBus"), 10  // 高优先级
);

// 兼容：裸指针重载（调用后所有权移交 EventBus，勿再手动 delete）
EventBus::self().publish<MyEvent>(new MyEvent(0, "legacy"), 0);

EventBus::self().pollEvents();
```

### 7.7 轮询事件

```cpp
void pollEvents();
```

- **功能**: 分发队列中的所有待处理事件
- **行为**: 按优先级顺序执行所有排队中的订阅者回调
- **线程安全**: 在主线程调用即可，EventBus 内部有线程 ID 检查

### 7.8 清空

```cpp
void clear();
```

- **功能**: 清空 EventBus 中所有已注册的订阅者和队列中待处理的事件

### 7.9 Runner 内部结构

```cpp
struct Runner {
    size_t         type_index;   // 事件类型哈希
    SubscriberID   id;          // 订阅者 ID
    AbstractEvent* sender;      // 事件对象指针
    size_t         priority;     // 优先级（越大越先）
};
```

---

## 8. 使用示例

### 8.1 SubEvent 基本定时器

```cpp
#include "Events/Events.hpp"
#include <iostream>

int main() {
    // 创建定时器事件（每秒执行一次，共执行 5 次）
    Tiny::EV::SubEvent timer(1, "Timer",
        [] { return true; },  // 条件：始终执行
        [](const std::atomic<bool>& running) {
            if (running) {
                std::cout << "Timer tick!" << std::endl;
            }
        }
    );
    
    timer.setDelayMS(1000);  // 1 秒间隔
    timer.setRepeatCount(5); // 执行 5 次
    timer.run();
    
    // 等待事件完成
    std::this_thread::sleep_for(std::chrono::seconds(6));
    
    return 0;
}
```

### 8.2 SubEvent 条件触发事件

```cpp
#include "Events/Events.hpp"
#include <iostream>
#include <atomic>

std::atomic<bool> shouldRun{false};

int main() {
    Tiny::EV::SubEvent conditionalEvent(2, "Conditional",
        [] { return shouldRun.load(); },  // 条件：shouldRun 为 true
        [](const std::atomic<bool>& running) {
            std::cout << "Condition met, executing!" << std::endl;
        }
    );
    
    conditionalEvent.setDelayMS(500);
    conditionalEvent.setRepeatCount(0);  // 无限循环
    conditionalEvent.run();
    
    // 3 秒后启用条件
    std::this_thread::sleep_for(std::chrono::seconds(3));
    shouldRun = true;
    
    // 再运行 5 秒
    std::this_thread::sleep_for(std::chrono::seconds(5));
    conditionalEvent.stop();
    
    return 0;
}
```

### 8.3 SubEvent 延迟初始化事件

```cpp
#include "Events/Events.hpp"
#include <iostream>

int main() {
    // 先创建空事件
    Tiny::EV::SubEvent delayedEvent(3, "Delayed");
    
    // 稍后设置回调
    int counter = 0;
    delayedEvent.setCondition([&counter] { return counter < 10; });
    delayedEvent.setEvent([&counter](const std::atomic<bool>& running) {
        if (running) {
            std::cout << "Count: " << ++counter << std::endl;
        }
    });
    
    delayedEvent.setDelayMS(100);
    delayedEvent.run();
    
    // 等待完成
    while (delayedEvent.isRunning()) {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    
    return 0;
}
```

### 8.4 SubEventsMap 多事件管理

```cpp
#include "Events/Events.hpp"
#include <iostream>
#include <vector>

int main() {
    std::vector<Tiny::EV::SubEvent> events;
    
    // 创建多个定时器
    for (int i = 0; i < 3; ++i) {
        events.emplace_back(i, "Timer" + std::to_string(i));
        events[i].setDelayMS(1000 * (i + 1));
        events[i].setRepeatCount(3);
        events[i].setEvent([i](const std::atomic<bool>&) {
            std::cout << "Event " << i << " triggered!" << std::endl;
        });
        events[i].run();
    }
    
    // 等待所有事件完成
    std::this_thread::sleep_for(std::chrono::seconds(10));
    
    return 0;
}
```

### 8.5 EventBus 发布/订阅

```cpp
#include "Events/Events.hpp"
#include <iostream>
#include <typeindex>

// 1. 定义自定义事件类型
struct LoginEvent : public Tiny::EV::AbstractEvent {
    std::string username;
    LoginEvent(std::string u)
        : Tiny::EV::AbstractEvent(std::type_index(typeid(LoginEvent))),
          username(std::move(u)) {}
};

struct LogoutEvent : public Tiny::EV::AbstractEvent {
    std::string username;
    LogoutEvent(std::string u)
        : Tiny::EV::AbstractEvent(std::type_index(typeid(LogoutEvent))),
          username(std::move(u)) {}
};

int main() {
    using namespace Tiny::EV;

    auto& bus = EventBus::self();

    // 2. 订阅事件
    bus.subscribe<LoginEvent>([](const AbstractEvent& e) {
        const auto& ev = static_cast<const LoginEvent&>(e);
        std::cout << "[LOGIN] " << ev.username << std::endl;
    });

    bus.subscribe<LogoutEvent>([](const AbstractEvent& e) {
        const auto& ev = static_cast<const LogoutEvent&>(e);
        std::cout << "[LOGOUT] " << ev.username << std::endl;
    });

    // 3. 发布事件（事件被加入队列，暂不分发）
    LoginEvent login("Alice");
    LogoutEvent logout("Alice");
    bus.publish<LoginEvent>(&login, 5);   // 优先级 5
    bus.publish<LogoutEvent>(&logout, 10); // 优先级 10（先执行）

    // 4. 轮询分发
    bus.pollEvents();
    // 输出:
    // [LOGOUT] Alice
    // [LOGIN] Alice

    // 5. 清理
    bus.clear();
    return 0;
}
```

### 8.6 EventBus 取消订阅

```cpp
#include "Events/Events.hpp"
#include <iostream>
#include <typeindex>

struct StatusEvent : public Tiny::EV::AbstractEvent {
    int code;
    StatusEvent(int c)
        : Tiny::EV::AbstractEvent(std::type_index(typeid(StatusEvent))),
          code(c) {}
};

int main() {
    using namespace Tiny::EV;

    auto& bus = EventBus::self();

    // 订阅并保存 ID
    SubscriberID id = bus.subscribe<StatusEvent>([](const AbstractEvent& e) {
        const auto& ev = static_cast<const StatusEvent&>(e);
        std::cout << "Status: " << ev.code << std::endl;
    });

    StatusEvent s1(200);
    bus.publish<StatusEvent>(&s1);
    bus.pollEvents();

    // 取消订阅
    bus.unsubscribe<StatusEvent>(id);

    StatusEvent s2(404);
    bus.publish<StatusEvent>(&s2);
    bus.pollEvents();  // 不再输出

    bus.clear();
    return 0;
}
```

---

## 9. 注意事项

### 9.1 SubEvent 线程安全

- `SubEvent` 类的成员函数不是线程安全的
- 不要在事件回调中修改事件自身的属性
- 使用原子变量或互斥锁保护共享数据

### 9.2 SubEvent 异常处理

事件回调中的异常会被捕获并输出到 stderr：

```cpp
Tiny::EV::SubEvent event(1, "Test",
    [](const std::atomic<bool>&) {
        throw std::runtime_error("Error!");
    }
);
// 输出: "Tiny::EV::SubEvent: An error has occurred: Error!"
```

### 9.3 SubEvent 停止事件

- `stop()` 只是设置停止标志，不会强制终止线程
- 事件会在下一次循环检查时退出
- 如果事件正在执行回调，会等待回调完成

### 9.4 SubEvent 资源管理

- 析构函数会自动调用 `stop()` 并等待线程结束
- 避免在事件运行时销毁事件对象
- 使用智能指针管理事件对象时确保生命周期足够长

### 9.5 SubEvent 延迟设置

- `setDelayMS()` 可以在事件运行时修改
- 修改后会在下一次等待时生效
- 最小延迟受系统调度影响，不宜设置过小（< 10ms）

### 9.6 EventBus 事件生命周期

- `publish()` 接收 `std::unique_ptr<AbstractEvent>` 或裸指针；传入后 EventBus 即接管事件对象所有权，并在 `pollEvents()` 分发完成后统一释放
- 传入裸指针重载时，所有权随之移交 EventBus，调用后**不应**再手动 `delete` 该对象，也不应继续访问它
- 不要在回调中修改传入的事件对象（`const AbstractEvent&` 引用不允许修改）
- `clear()` 会清空队列中待分发的事件对象，调用后不要再访问已发布的事件指针

### 9.7 EventBus 类型匹配

- `subscribe<T>()` 和 `publish<T>()` 的模板参数 `T` 必须与事件实际类型完全一致
- 事件类型的哈希通过 `std::type_index(typeid(T)).hash_code()` 计算
- 自定义事件类型必须继承 `AbstractEvent` 并在构造时传入 `std::type_index(typeid(自己的类型))`

### 9.8 EventBus 优先级

- 优先级 `size_t` 值越大越先执行
- 相同优先级的订阅者执行顺序取决于内部队列顺序，不保证稳定
- 优先级排序在 `pollEvents()` 时统一执行（而非每次 `publish()` 后）

### 9.9 EventBus 单例

- EventBus 为单例模式，全局共享同一个实例
- 多模块同时使用时注意避免重复订阅
- `clear()` 会移除所有订阅，使用时需谨慎
