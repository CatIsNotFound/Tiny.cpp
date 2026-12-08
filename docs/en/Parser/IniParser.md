# Parser Module - Ini Parser

Namespace: `Tiny::Ini`

---

## Table of Contents

1. [Module Overview](#1-module-overview)
2. [Namespace Migration](#2-namespace-migration)
3. [Header File](#3-header-file)
4. [Type Definitions](#4-type-definitions)
5. [Enum Definitions](#5-enum-definitions)
6. [Parser Class](#6-parser-class)
7. [Usage Examples](#7-usage-examples)
8. [Migration Guide](#8-migration-guide)
9. [Notes](#9-notes)

---

## 1. Module Overview

The Ini Parser provides INI configuration file parsing and manipulation functionality, supporting group-based key-value pair storage, parsing from strings, and dumping back to INI format.

### Core Features

- **Group-Based Organization**: Supports organizing key-value pairs into named groups (sections)
- **String Parsing**: Can parse INI-formatted strings into structured data
- **Serialization**: Can dump internal data structure back to INI format string
- **Flexible Access**: Provides multiple ways to access and modify configuration data
- **Default Group**: Supports ungrouped keys with a default "ungrouped" section

---

## 2. Namespace Migration

Starting from the latest version, the Ini Parser has moved into the `Tiny::Ini` namespace. All old names are preserved as **deprecated aliases** and will be removed in a future major version.

| Old (Deprecated) | New |
|------------------|-----|
| `Tiny::IniParser` | `Tiny::Ini::Parser` |
| `Tiny::IniParserError` | `Tiny::Ini::ParseError` |
| `Tiny::IniConf` | `Tiny::Ini::Conf` |
| `Tiny::IniGroup` | `Tiny::Ini::Group` |
| `Tiny::IniMap` | `Tiny::Ini::Map` |

The deprecated aliases are defined as:

```cpp
namespace Tiny {
    using IniConf = Ini::Conf;      // deprecated
    using IniGroup = Ini::Group;    // deprecated
    using IniMap = Ini::Map;        // deprecated
    API_DEPRECATED("Please use Tiny::Ini::ParseError instead!")
    typedef Ini::ParseError IniParserError;
    API_DEPRECATED("Please use Tiny::Ini::Parser instead!")
    typedef Ini::Parser IniParser;
}
```

> Existing code using the old names will still compile but will emit deprecation warnings. Please migrate to the new namespace as soon as possible.

---

## 3. Header File

```cpp
#include "Parser/IniParser.hpp"
```

All public API is inside the `Tiny::Ini` namespace.

---

## 4. Type Definitions

All type aliases are now defined inside `Tiny::Ini`:

```cpp
namespace Tiny::Ini {
    using Conf  = std::pair<std::string, std::string>;
    using Group = std::vector<Conf>;
    using Map   = std::unordered_map<std::string, Group>;
}
```

| Type Alias | Underlying Type | Description |
|------------|-----------------|-------------|
| `Tiny::Ini::Conf` | `std::pair<std::string, std::string>` | A single key-value pair |
| `Tiny::Ini::Group` | `std::vector<Conf>` | A collection of key-value pairs in a group |
| `Tiny::Ini::Map` | `std::unordered_map<std::string, Group>` | Map of group names to their key-value pairs |

---

## 5. Enum Definitions

### 5.1 ParseError Enum

```cpp
namespace Tiny::Ini {
    enum class ParseError : uint8_t {
        Success,
        InvalidCharacter,
        InvalidFormat
    };
}
```

| Enum Value | Value | Description |
|------------|-------|-------------|
| `Success` | 0 | Parse or operation completed successfully |
| `InvalidCharacter` | 1 | Encountered invalid character in INI content |
| `InvalidFormat` | 2 | INI format is invalid or malformed |

---

## 6. Parser Class

### 6.1 Class Overview

Main parser class for reading and writing INI data. Located at `Tiny::Ini::Parser`.

### 6.2 Constructors

```cpp
Tiny::Ini::Parser();
Tiny::Ini::Parser(const std::string& group_name);
```

| Constructor | Description |
|-------------|-------------|
| `Parser()` | Creates parser with default group `"ungrouped"` |
| `Parser(group_name)` | Creates parser with specified initial group |

### 6.3 Parsing and Serialization

#### parse (no parameters)

```cpp
Tiny::Ini::ParseError parse();
```

Parse the internal context string set previously.

#### parse (with buffer)

```cpp
Tiny::Ini::ParseError parse(const char* context, size_t length);
```

#### parse (with string)

```cpp
Tiny::Ini::ParseError parse(const std::string& context);
```

#### dump

```cpp
std::string dump(bool include_empty_group = true);
```

Serialize all data to an INI-formatted string. When `include_empty_group` is `true`, groups with no keys are also included.

### 6.4 Group Management

```cpp
void setGroup(const std::string& group);
const std::string& currentGroupName() const;
void removeGroup(const std::string& group = {});
```

- `setGroup` — Set the current working group; all subsequent key operations affect this group.
- `currentGroupName` — Returns the name of the group currently being operated on.
- `removeGroup` — Removes a group and all its keys. When called with an empty string (default), removes the current group.

### 6.5 Key-Value Operations

```cpp
void setValue(const std::string &key, std::string &value);
void unsetValue(const std::string& key);
std::string value(const std::string& key, bool parse_escaped_char = true, bool *ok = nullptr);
void clearKeys();                       // Clear keys in current group
void clearKeys(const std::string &group); // Clear keys in specified group
```

- `setValue` — Sets a key-value pair in the current group. If the key already exists, its value is updated. Note: `value` is passed by reference and may be modified internally.
- `unsetValue` — Removes a key from the current group.
- `value` — Retrieves a value by key. When `ok` is non-null, it is set to `true` if the key was found, `false` otherwise. When `parse_escaped_char` is `true`, escape sequences (`\n`, `\t`, `\\`) are interpreted.
- `clearKeys` — Removes all key-value pairs from a group.

### 6.6 Query Functions

```cpp
bool isKey(const std::string& key) const;
std::vector<std::string> keys() const;           // Keys in current group
std::vector<std::string> groups() const;          // All group names
size_t keysCount() const;                         // Keys in current group
size_t groupsCount() const;                       // Total groups
```

### 6.7 operator[]

```cpp
std::string& operator[](const std::string& key);
```

Gets or creates a value reference by key. If the key does not exist in the current group, it is created with an empty string value.

---

## 7. Usage Examples

### 7.1 Basic Parsing

```cpp
#include "Parser/IniParser.hpp"
#include <iostream>

int main() {
    Tiny::Ini::Parser parser;

    std::string ini_content = R"(
[database]
host=localhost
port=3306
username=root

[server]
address=0.0.0.0
port=8080
)";

    Tiny::Ini::ParseError err = parser.parse(ini_content);
    if (err != Tiny::Ini::ParseError::Success) {
        std::cerr << "Parse error!" << std::endl;
        return 1;
    }

    // Access values
    parser.setGroup("database");
    std::cout << "Database host: " << parser.value("host") << std::endl;
    std::cout << "Database port: " << parser.value("port") << std::endl;

    parser.setGroup("server");
    std::cout << "Server address: " << parser.value("address") << std::endl;

    return 0;
}
```

### 7.2 Building Configuration Programmatically

```cpp
#include "Parser/IniParser.hpp"

int main() {
    Tiny::Ini::Parser parser;

    parser.setGroup("database");
    std::string host = "localhost";
    std::string port = "3306";
    parser.setValue("host", host);
    parser.setValue("port", port);

    parser.setGroup("server");
    std::string addr = "0.0.0.0";
    std::string srv_port = "8080";
    parser.setValue("address", addr);
    parser.setValue("port", srv_port);

    std::string output = parser.dump();
    std::cout << output << std::endl;

    std::cout << "Total groups: " << parser.groupsCount() << std::endl;
    return 0;
}
```

### 7.3 Using operator[] for Quick Access

```cpp
#include "Parser/IniParser.hpp"

int main() {
    Tiny::Ini::Parser parser("config");

    parser["username"] = "admin";
    parser["password"] = "secret";
    parser["timeout"]  = "30";

    std::cout << "Username: " << parser["username"] << std::endl;

    if (parser.isKey("username")) {
        std::cout << "Username is configured" << std::endl;
    }

    for (const auto& key : parser.keys()) {
        std::cout << "  - " << key << std::endl;
    }

    return 0;
}
```

### 7.4 Error Handling

```cpp
Tiny::Ini::Parser parser;

std::string invalid_ini = R"(
[database]
host=localhost
invalid line without equals
port=3306
)";

auto err = parser.parse(invalid_ini);

switch (err) {
    case Tiny::Ini::ParseError::Success:
        std::cout << "Parse successful" << std::endl;
        break;
    case Tiny::Ini::ParseError::InvalidCharacter:
        std::cerr << "Error: Invalid character in INI content" << std::endl;
        break;
    case Tiny::Ini::ParseError::InvalidFormat:
        std::cerr << "Error: Invalid INI format" << std::endl;
        break;
}
```

### 7.5 Value Retrieval with Status Check

```cpp
Tiny::Ini::Parser parser;
parser.parse(ini_content);
parser.setGroup("settings");

bool found = false;
std::string theme = parser.value("theme", true, &found);

if (found) {
    std::cout << "Theme: " << theme << std::endl;
} else {
    std::cout << "Theme not set, using default" << std::endl;
}
```

---

## 8. Migration Guide

If your code currently uses the old `Tiny::IniParser` API, follow these steps to migrate:

### Step 1: Rename the class

```cpp
// Before (deprecated, will be removed)
Tiny::IniParser parser;

// After
Tiny::Ini::Parser parser;
```

### Step 2: Rename the error enum

```cpp
// Before
Tiny::IniParserError err = parser.parse(content);

// After
Tiny::Ini::ParseError err = parser.parse(content);
```

### Step 3: Rename type aliases (if used)

```cpp
// Before
Tiny::IniConf kv;
Tiny::IniGroup group;
Tiny::IniMap map;

// After
Tiny::Ini::Conf kv;
Tiny::Ini::Group group;
Tiny::Ini::Map map;
```

### Step 4: Search and replace

Use your IDE's find-and-replace to apply these changes across your codebase:

| Find | Replace |
|------|---------|
| `Tiny::IniParserError` | `Tiny::Ini::ParseError` |
| `Tiny::IniParser` | `Tiny::Ini::Parser` |
| `Tiny::IniMap` | `Tiny::Ini::Map` |
| `Tiny::IniGroup` | `Tiny::Ini::Group` |
| `Tiny::IniConf` | `Tiny::Ini::Conf` |

> Tip: The old names still work but produce compile-time deprecation warnings. Migrate when convenient.

---

## 9. Notes

### 9.1 INI Format

```ini
; This is a comment
# This is also a comment

[group_name]
key1=value1
key2=value2

[another_group]
key3=value3
```

### 9.2 Default Group Behavior

- Keys defined before any group header are placed in the `"ungrouped"` group by default.
- The default group name can be overridden by passing a name to the constructor.
- Use `setGroup("ungrouped")` to access keys without a group header.

### 9.3 Escape Character Handling

- `value()` has a `parse_escaped_char` parameter (default: `true`).
- When enabled, `\n`, `\t`, `\\` and other escape sequences are interpreted.
- Set to `false` to retrieve raw value strings.

### 9.4 Thread Safety

The parser is **not thread-safe**. External synchronization is required if shared across threads.

### 9.5 Group and Key Operations

- Groups are created automatically when first referenced.
- Removing a group removes all its key-value pairs.
- `clearKeys()` without parameters clears the current group only.
- `clearKeys(group_name)` clears a specific group.
