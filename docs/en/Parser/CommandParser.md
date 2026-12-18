# Parser Module - CommandParser Class

Namespace: `Tiny`

---

## Table of Contents

1. [Class Overview](#1-class-overview)
2. [Header File](#2-header-file)
3. [Type Definitions](#3-type-definitions)
4. [Data Structures](#4-data-structures)
5. [Constructors and Destructor](#5-constructors-and-destructor)
6. [Member Functions](#6-member-functions)
7. [Static Member Functions](#7-static-member-functions)
8. [Usage Examples](#8-usage-examples)
9. [Notes](#9-notes)

---

## 1. Class Overview

The `CommandParser` class provides command-line argument parsing functionality, supporting GNU-style long/short options, value-bearing parameters, default value settings, and more.

### Core Features

- **Long/Short Options**: Supports both `--long` and `-s` formats
- **Value-bearing Parameters**: Supports `--option value` and `--option=value` formats
- **Default Values**: Can set default values for options
- **Long-only Options**: Supports long-format only options
- **Default Commands**: Supports default commands without option prefix
- **Value Placeholders**: Customizable placeholder shown in help text (default: `VAL`)

---

## 2. Header File

```cpp
#include "Parser/CommandParser.hpp"
```

---

## 3. Type Definitions

```cpp
using iter = std::unordered_map<std::string, Command>::iterator;
using constIter = std::unordered_map<std::string, Command>::const_iterator;
```

---

## 4. Data Structures

### 4.1 Command Structure

```cpp
struct Command {
    std::string option_name{};
    std::string short_options{};
    std::string description{};
    bool full_option_only{false};
    bool is_default_command{false};
    bool is_required{false};
    bool has_value{false};
    bool is_last_command{false};
    std::string value{};
    std::string default_value{};
    std::string value_placeholder{"VAL"};
};
```

| Field | Type | Description |
|-------|------|-------------|
| `option_name` | `std::string` | Long option name (e.g., "help") |
| `short_options` | `std::string` | Short option character set |
| `description` | `std::string` | Option description text |
| `full_option_only` | `bool` | `true` means short option not supported |
| `is_default_command` | `bool` | Whether it is a default execution command |
| `is_required` | `bool` | Whether this option is required |
| `has_value` | `bool` | Whether this option requires a parameter value |
| `is_last_command` | `bool` | If `true`, parsing stops after this command (all required commands after this one are ignored) |
| `value` | `std::string` | Actual value obtained after parsing |
| `default_value` | `std::string` | Default value when not provided |
| `value_placeholder` | `std::string` | Placeholder shown in help text when `has_value` is true. Default: `"VAL"` |

### 4.2 ParseError Enum

```cpp
enum class ParseError : uint8_t {
    NoError,
    UnknownOption,
    FullOptionOnly,
    InvalidValue,
    MissingArgument,
    FormatError,
    MissingDefaultCommand
};
```

| Enum Value | Value | Description |
|------------|-------|-------------|
| `NoError` | 0 | Parse successful |
| `UnknownOption` | 1 | Encountered undefined option |
| `FullOptionOnly` | 2 | Short format used for long-only option |
| `InvalidValue` | 3 | Parameter value invalid or empty |
| `MissingArgument` | 4 | Required parameter value missing |
| `FormatError` | 5 | Parameter format error |
| `MissingDefaultCommand` | 6 | Missing default command |

---

## 5. Constructors and Destructor

### 5.1 Constructor

```cpp
CommandParser(int argc, char** argv);
```

### 5.2 Destructor

```cpp
~CommandParser() = default;
```

---

## 6. Member Functions

### 6.1 Adding Commands

#### addCommand

```cpp
bool addCommand(const std::string& command_name,
                const std::string& short_options,
                const std::string& description = {},
                bool has_value = false,
                const std::string& default_value = {},
                bool is_required = false,
                bool default_command = false,
                const std::string& placeholder = "VAL");
```

- **New parameter**: `placeholder` — Custom value placeholder displayed in help output when the command takes a value. Defaults to `"VAL"`. Overrides the `Command::value_placeholder` field.
- **Return Value**: `true` on success (name not duplicate).

#### addFullCommand

```cpp
bool addFullCommand(const std::string& command_name,
                    const std::string& description,
                    bool has_value = false,
                    const std::string& default_value = {},
                    bool is_required = false,
                    bool default_command = false,
                    const std::string& placeholder = "VAL");
```

Adds a long-format only command. Does not accept short options.

- **New parameter**: `placeholder` — Custom value placeholder. Default `"VAL"`.

#### addLastCommand

```cpp
bool addLastCommand(const std::string& command_name,
                    const std::string& short_options,
                    const std::string& description = {},
                    bool has_value = false,
                    const std::string& default_value = {},
                    const std::string& placeholder = "VAL");
```

Adds a command that, once matched, stops all further parsing. Any required commands after this one are ignored.

- **New parameter**: `placeholder` — Custom value placeholder. Default `"VAL"`.

#### addFullLastCommand

```cpp
bool addFullLastCommand(const std::string& command_name,
                        const std::string& description = {},
                        bool has_value = false,
                        const std::string& default_value = {},
                        const std::string& placeholder = "VAL");
```

Long-only variant of `addLastCommand`.

- **New parameter**: `placeholder` — Custom value placeholder. Default `"VAL"`.

### 6.2 Removing Commands

```cpp
bool remove(const std::string& command_name);
void clear();
```

### 6.3 Execute Parsing

```cpp
ParseError exec(int* parsed_command_count = nullptr,
                int* err_arg_n = nullptr,
                std::vector<std::string>* missing_command_list = nullptr);
```

#### execCommandList

```cpp
const std::vector<Command>& execCommandList() const;
```

- **Function**: Get the parsed command list
- **Return Value**: Reference to `std::vector<Command>` containing all parsed commands

### 6.4 Generate Help Information

```cpp
std::string generateHelpInfo(uint32_t max_width = 64,
                             bool sort_option_name = false,
                             bool show_options_only = false) const;
```

- **Parameter `max_width`**: Type is `uint32_t` (not `uint8_t`). Maximum description width for help formatting. Default: 64.

### 6.5 Command Renaming and Last Command Query

#### renameCommand

```cpp
bool renameCommand(const std::string &command_name, const std::string &new_name);
```

Renames an existing command. Returns `true` on success, `false` if the original name does not exist or the new name conflicts.

#### lastCommandName

```cpp
const std::string& lastCommandName() const;
```

Returns the name of the last parsed command, or an empty string if no command was parsed yet. Useful for determining which subcommand triggered parsing.

### 6.6 Query Functions

```cpp
size_t size() const;
bool exist(const std::string& command_name) const;
const Command& at(const std::string& command_name) const;
```

#### DEPRECATED — get and operator[]

```cpp
API_DEPRECATED("This function will not be available since next version, please don't use it!")
Command& get(const std::string& command_name);

API_DEPRECATED("This function will not be available since next version, please don't use it!")
Command& operator[](const std::string& command_name);
```

> Use `at()` instead. `get()` and `operator[]` are deprecated and will be removed in a future version.

### 6.7 Iterators

```cpp
iter begin();
iter end();
constIter cbegin() const;
constIter cend() const;
```

---

## 7. Static Member Functions

```cpp
static const char* getParseErrorName(ParseError error);
```

---

## 8. Usage Examples

### 8.1 Basic Usage (using `at()` instead of deprecated `operator[]`)

```cpp
#include "Parser/CommandParser.hpp"
#include <iostream>

int main(int argc, char** argv) {
    Tiny::CommandParser parser(argc, argv);

    parser.addCommand("help", "h", "Show help information");
    parser.addCommand("output", "o", "Output file", true, "output.txt", false, false, "FILE");
    parser.addFullCommand("verbose", "Verbose output", false, "", true);

    auto err = parser.exec();
    if (err != Tiny::CommandParser::ParseError::NoError) {
        std::cerr << "Parse error: "
                  << Tiny::CommandParser::getParseErrorName(err) << std::endl;
        return 1;
    }

    // Use at() (const reference) instead of deprecated operator[]
    if (parser.exist("help")) {
        std::cout << "Usage: myapp [options]" << std::endl;
        return 0;
    }

    if (parser.exist("output")) {
        const auto& cmd = parser.at("output");
        std::cout << "Output file: " << cmd.value << std::endl;
    }

    return 0;
}
```

### 8.2 Custom Value Placeholder

```cpp
parser.addCommand("input", "i", "Input file path", true, {}, false, false, "PATH");
parser.addCommand("count", "n", "Number of iterations", true, "10", false, false, "N");

// Help output shows:
//   -i, --input PATH      Input file path
//   -n, --count N         Number of iterations   (default: 10)
```

### 8.3 Subcommand with Last Command

```cpp
parser.addFullLastCommand("init", "Initialize project");
parser.addFullLastCommand("build", "Build project");
parser.addFullLastCommand("clean", "Clean project");
parser.addCommand("config", "c", "Config file", true, ".projectrc");

auto err = parser.exec();
if (err != Tiny::CommandParser::ParseError::NoError) {
    // ...
}

// Determine which subcommand matched
std::string subcmd = parser.lastCommandName();
if (subcmd == "init") {
    // ...
} else if (subcmd == "build") {
    // ...
}
```

### 8.4 Generating Help

```cpp
std::string help = parser.generateHelpInfo(80, true, false);
// max_width=80, sort alphabetically by option name, show all
std::cout << help << std::endl;
```

---

## 9. Notes

### 9.1 Deprecated API

| Symbol | Replacement |
|--------|-------------|
| `get()` | `at()` |
| `operator[]` | `at()` |

### 9.2 Command Name Conflicts

- Long option names must be unique.
- `renameCommand` fails if the new name already exists.
- Short option characters can be shared across multiple commands.

### 9.3 Value Placeholder

The placeholder string appears in help text when a command takes a value. You can customize it at add time or by modifying the `Command::value_placeholder` field directly:

```cpp
parser.at("output").value_placeholder = "FILENAME";
```

### 9.4 Last Command Behavior

When a command added via `addLastCommand` or `addFullLastCommand` is matched, parsing stops immediately and all subsequent required commands are ignored. Use this for subcommand patterns (e.g., `git commit -m ...` vs `git help`).

### 9.5 Iterator Usage

```cpp
for (const auto& [name, cmd] : parser) {
    std::cout << name << ": " << cmd.description << std::endl;
}
```
