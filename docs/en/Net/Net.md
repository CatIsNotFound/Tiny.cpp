# Net::Socket Module

Namespace: `Tiny::Net`

---

## Table of Contents

1. [Module Overview](#1-module-overview)
2. [Header File](#2-header-file)
3. [Type Definitions](#3-type-definitions)
4. [Enum Definitions](#4-enum-definitions)
5. [Address Class](#5-address-class)
6. [OptionValue Struct](#6-optionvalue-struct)
7. [Socket Class](#7-socket-class)
8. [Advanced Extension (SocketAdv.hpp)](#8-advanced-extension-socketadvhpp)
9. [Free Functions](#9-free-functions)
10. [Usage Examples](#10-usage-examples)
11. [Notes](#11-notes)

---

## 1. Module Overview

The `Net` module provides cross-platform network programming functionality, containing core classes for network communication:

- **Address Class**: IPv4/IPv6 address management, supports address parsing, validation, and port configuration
- **Socket Class**: TCP/UDP/SCTP socket operations, supports connection, binding, listening, data transmission, and socket option configuration
- **OptionValue Struct**: Flexible value container for socket options, supports multiple data types
- **PortProtocol Enum**: Common protocol port definitions (HTTP, HTTPS, SSH, FTP, etc.)

The module supports both Windows and Unix-like systems (Linux, macOS) through conditional compilation macros.

---

## 2. Header File

```cpp
// Basic usage
#include "Net/Socket.hpp"

// Advanced custom socket options (only when needed)
#include "Net/SocketAdv.hpp"
```

**p.s: On Windows, when compiling a single file, you need to manually link the `ws2_32` library.**

**Platform Macros**:
- `TINY_CPP_MY_OS_WINDOWS` - Enable Windows socket support
- `TINY_CPP_MY_OS_UNIX` - Enable Unix socket support (Linux, macOS, etc.)

If not explicitly defined, the module automatically detects the platform based on `_WIN32`, `_WIN64`, `__APPLE__`, `__linux__`, or `__unix__` macros.

---

## 3. Type Definitions

### 3.1 Handle Type

```cpp
#ifdef TINY_CPP_MY_OS_WINDOWS
    using Handle = uint64_t;
#elif defined(TINY_CPP_MY_OS_UNIX)
    using Handle = int;
#endif
```

**Description**: Platform-specific socket handle type. On Windows, it's a 64-bit unsigned integer (SOCKET type). On Unix systems, it's an integer file descriptor.

### 3.2 NetDatas Type

```cpp
using NetDatas = std::vector<char>;
```

**Description**: Byte array type for network data transmission, used for binary send/receive operations.

---

## 4. Enum Definitions

### 4.1 PortProtocol Enum

```cpp
enum class PortProtocol : uint16_t {
    ANY   = 0,
    HTTP  = 80,
    HTTPS = 443,
    SOCKS = 1080,
    // ... more protocols
};
```

**Description**: Enumeration of common network protocol port numbers.

| Category | Protocol | Port | Description |
|----------|----------|------|-------------|
| **Web** | `ANY` | 0 | Any port |
| | `HTTP` | 80 | Hypertext Transfer Protocol |
| | `HTTPS` | 443 | HTTP Secure |
| | `SOCKS` | 1080 | SOCKS proxy protocol |
| **Network Services** | `DHCP_Server` | 67 | DHCP Server |
| | `DHCP_Client` | 68 | DHCP Client |
| | `NTP` | 123 | Network Time Protocol |
| | `SNMP_UDP` | 161 | SNMP over UDP |
| | `SNMP_Trap` | 162 | SNMP Trap |
| | `BGP` | 179 | Border Gateway Protocol |
| **Remote Access** | `SSH` | 22 | Secure Shell |
| | `Telnet` | 23 | Telnet protocol |
| | `RDP` | 3389 | Remote Desktop Protocol |
| | `VNC` | 5900 | Virtual Network Computing |
| **File Transfer** | `FTP_Con` | 21 | FTP Control connection |
| | `FTP_Data` | 20 | FTP Data connection |
| | `FTPS_Con` | 990 | FTP Secure Control |
| | `FTPS_Data` | 989 | FTP Secure Data |
| | `SFTP` | 22 | SSH File Transfer Protocol |
| | `TFTP` | 69 | Trivial File Transfer Protocol |
| | `NFS` | 2049 | Network File System |
| | `SMB` | 445 | Server Message Block |
| **Email** | `SMTP` | 25 | Simple Mail Transfer Protocol |
| | `SMTP_TLS` | 587 | SMTP with TLS |
| | `POP3` | 110 | Post Office Protocol v3 |
| | `POP3S` | 995 | POP3 Secure |
| | `IMAP` | 143 | Internet Message Access Protocol |
| | `IMAPS` | 993 | IMAP Secure |
| **DNS** | `DNS` | 53 | Domain Name System |
| | `DoT` | 853 | DNS over TLS |
| | `DoH` | 443 | DNS over HTTPS |
| | `DoQ` | 853 | DNS over QUIC |
| **Streaming** | `RTMP` | 1935 | Real-Time Messaging Protocol |
| | `RTSP` | 554 | Real Time Streaming Protocol |
| | `SIP` | 5060 | Session Initiation Protocol |
| | `SIPS` | 5061 | SIP Secure |
| **Database** | `MySQL` | 3306 | MySQL Database |
| | `PostgreSQL` | 5432 | PostgreSQL Database |
| | `MongoDB` | 27017 | MongoDB Database |
| | `Redis` | 6379 | Redis Cache |
| | `MS_SQL` | 1433 | Microsoft SQL Server |
| | `Oracle` | 1521 | Oracle Database |
| | `Elasticsearch` | 9200 | Elasticsearch |
| **Messaging** | `MQTT` | 1883 | Message Queuing Telemetry Transport |
| | `MQTTS` | 8883 | MQTT Secure |
| | `AMQP` | 5672 | Advanced Message Queuing Protocol |
| | `Kafka` | 9092 | Apache Kafka |

### 4.2 SocketError Enum

```cpp
enum class SocketError : uint8_t {
    Success,
    InvalidParameter,
    SocketOptionError,
    ProtoNotSupported,
    SocketIsNotOpened,
    SocketClosed,
    SocketInUse,
    AddressInUse,
    AddressNotAvailable,
    AddressNotSupport,
    ConnectionRefused,
    ConnectionInProgress,
    ConnectionInUsed,
    ConnectionReset,
    ConnectionAborted,
    ConnectionTimeout,
    NetworkUnreachable,
    HostUnreachable,
    NetworkDown,
    MessageTooLong,
    ResourceUnavailable,
    OperationDenied = 249,
    SystemResourceLimit,
    OperationInProgress,
    OperationCancelled,
    OperationNotSupported,
    SegmentationFault,
    UnknownError
};
```

**Description**: Socket operation error codes.

| Error Code | Description |
|------------|-------------|
| `Success` | Operation successful |
| `InvalidParameter` | Invalid IP address or protocol |
| `SocketOptionError` | Failed to set socket option |
| `ProtoNotSupported` | Protocol not supported or socket type mismatch |
| `SocketIsNotOpened` | Socket has not been opened |
| `SocketClosed` | Socket has been closed |
| `SocketInUse` | Socket is already in use |
| `AddressInUse` | Requested address or port is in use |
| `AddressNotAvailable` | Address is not available |
| `AddressNotSupport` | Address not supported (host not found or not UP) |
| `ConnectionRefused` | Connection refused by remote host |
| `ConnectionInProgress` | Connection attempt in progress |
| `ConnectionInUsed` | Connection already in use |
| `ConnectionReset` | Connection reset by peer |
| `ConnectionAborted` | Connection aborted |
| `ConnectionTimeout` | Connection attempt timed out |
| `NetworkUnreachable` | Network is unreachable |
| `HostUnreachable` | Host is unreachable |
| `NetworkDown` | Network interface is down |
| `MessageTooLong` | Received message is too long |
| `ResourceUnavailable` | Resource temporarily unavailable |
| `OperationDenied` | Permission denied (error code 249) |
| `SystemResourceLimit` | OS resource limit exceeded |
| `OperationInProgress` | Operation in progress |
| `OperationCancelled` | Operation manually cancelled by user |
| `OperationNotSupported` | Operation not supported (e.g., accept on non-listening socket) |
| `SegmentationFault` | Segmentation fault occurred |
| `UnknownError` | Unknown error |

### 4.3 SocketType Enum

```cpp
enum class SocketType : uint8_t {
    TCP,
    UDP,
    SCTP,
    ICMP,
    ICMPv6,
    /// @warning This enum value will be deprecated after v0.4.x.
    /// @deprecated It will be removed in next version.
    ICMPV6 = 4,
    Custom
};
```

`ICMPV6 = 4` is a deprecated backward-compatibility alias for `ICMPv6` (same value).

### 4.4 SocketState Enum

```cpp
enum class SocketState : uint8_t {
    Unused,
    Closed,
    Bound,
    /// @warning This enum value is never used for parsing network address.
    /// @deprecated It will be removed in next version.
    ParsingAddress,
    Connecting,
    Connected,
    Listening,
    Closing,
    Shutdown
};
```

**Description**: Socket lifecycle state.

| State | Description |
|-------|-------------|
| `Unused` | Socket not initialized or closed |
| `Closed` | Socket is closed |
| `Bound` | Socket bound to local address |
| `ParsingAddress` | **(DEPRECATED)** Never actually used. Will be removed in next version. |
| `Connecting` | Connection attempt in progress |
| `Connected` | Successfully connected to peer |
| `Listening` | Socket listening for incoming connections |
| `Closing` | Socket closing in progress |
| `Shutdown` | Socket has been shut down |

### 4.5 SocketOption Enum

```cpp
enum class SocketOption : uint8_t {
    AllowedBroadcast = 1,
    DontRoute,
    KeepAlive,
    NoDelay,
    MaxSegmentSize,
    KeepIdle,
    KeepInterval,
    KeepCount,
    SendBufSize,
    RecvBufSize,
    SendBufTimeout,
    RecvBufTimeout,
    Linger,
    ReuseAddr,
    TTL,
    TOS,
    MulticastTTL,
    MulticastLoopback,
    AddMembership,
    RemoveMembership,
    MapIPv6Only,
    MulticastLoopbackIPv6,
    JoinGroup,
    LeaveGroup,
    UnicastHops,
    MulticastHops,
    NonBlocking,
    NativeSocketError = 255
};
```

**Description**: Socket configuration options.

| Option                    | Value Type | Support | Description |
|---------------------------|------------|---------|-------------|
| `AllowedBroadcast`        | int (bool) | Set/Get | Enable sending/receiving broadcast packets (IPv4 only) |
| `DontRoute`               | int (bool) | Set/Get | Bypass routing table; send directly to network interface |
| `KeepAlive`               | int (bool) | Set/Get | Enable TCP keep-alive probing |
| `NoDelay`                 | int (bool) | Set/Get | Disable Nagle's algorithm to reduce latency (TCP only) |
| `MaxSegmentSize`          | int | Set/Get | TCP maximum segment size (MSS). OS: Linux, macOS, Windows 10+ |
| `KeepIdle`                | int | Set/Get | Seconds of inactivity before sending a keep-alive probe. OS: Linux, macOS, Windows 10+ |
| `KeepInterval`            | int | Set/Get | Interval in seconds between keep-alive probes. OS: Linux, macOS, Windows 10+ |
| `KeepCount`               | int | Set/Get | Maximum probes sent before declaring connection lost. OS: Linux, macOS, Windows 10+ |
| `SendBufSize`             | int | Set/Get | Maximum send buffer size |
| `RecvBufSize`             | int | Set/Get | Maximum receive buffer size |
| `SendBufTimeout`          | platform-specific | Set/Get | Send buffer timeout (Windows: int milliseconds; others: timeval*) |
| `RecvBufTimeout`          | platform-specific | Set/Get | Receive buffer timeout (Windows: int milliseconds; others: timeval*) |
| `Linger`                  | linger* | Set/Get | Control how the socket closes gracefully |
| `ReuseAddr`               | int (bool) | Set/Get | Allow reusing local addresses |
| `TTL`                     | int | Set/Get | Time-to-live of IP packets |
| `TOS`                     | int | Set/Get | IP type of service |
| `MulticastTTL`            | int | Set/Get | Time-to-live of multicast packets |
| `MulticastLoopback`       | int (bool) | Set/Get | Allow multicast data to loop back to the local machine |
| `AddMembership`           | ip_mreq* | Set/Get | Add IP group membership (IPv4 only) |
| `RemoveMembership`        | ip_mreq* | Set/Get | Remove IP group membership (IPv4 only) |
| `MapIPv6Only`             | int (bool) | Set/Get | Disable IPv4-mapped IPv6 addresses |
| `MulticastLoopbackIPv6`   | int (bool) | Set/Get | Allow multicast data to loop back to the local machine (IPv6 only) |
| `JoinGroup`               | ipv6_mreq* | Set/Get | Join an IPv6 multicast group |
| `LeaveGroup`              | ipv6_mreq* | Set/Get | Leave an IPv6 multicast group |
| `UnicastHops`             | int | Set/Get | IP unicast hop limit (IPv6 only) |
| `MulticastHops`           | int | Set/Get | IP multicast hop limit (IPv6 only) |
| `NonBlocking`             | int (bool) | Set | Enable non-blocking mode |
| `NativeSocketError`       | int | Get | Get the current native socket error code |

---

## 5. Address Class

### 5.1 Class Overview

IPv4/IPv6 address management class. Supports address parsing, validation, port configuration, and address family conversion.

### 5.2 Constructors

```cpp
Address();                                                      // Default constructor
Address(const char* address, uint16_t port, bool use_ipv6 = false);
Address(const char* address, PortProtocol protocol_num, bool use_ipv6 = false);
```

### 5.3 Copy Control

```cpp
Address(const Address&) = delete;              // Copy prohibited
Address& operator=(const Address&) = delete;   // Copy assignment prohibited
Address(Address&& addr) noexcept;              // Move constructor
Address& operator=(Address&& addr) noexcept;   // Move assignment
```

### 5.4 Comparison Operators

```cpp
bool operator==(const Address& addr) const;
bool operator!=(const Address& addr) const;
```

### 5.5 Member Functions

#### toString

```cpp
std::string toString(bool* ok = nullptr) const;
```

#### address

```cpp
void* address() const;
```

Get raw address structure pointer (sockaddr_in or sockaddr_in6).

#### port

```cpp
uint16_t port() const;
```

#### isValid

```cpp
bool isValid() const;
```

Check if address is valid (was successfully parsed).

#### isSpecified

```cpp
bool isSpecified() const;
```

Check whether the address has been explicitly specified (not just a default).

#### isIPv6

```cpp
bool isIPv6() const;
```

#### setAddress (3 overloads)

```cpp
void setAddress(const char* address, uint16_t port, bool use_ipv6 = false);
void setAddress(const char* address, PortProtocol port, bool use_ipv6 = false);
void setAddress(const Address& address);     // Copy from another Address object
```

#### setPort (2 overloads)

```cpp
void setPort(uint16_t port);
void setPort(PortProtocol protocol_num);
```

#### validate

```cpp
bool validate();
```

Validate the current address configuration. Returns `true` if the address and port combination is valid.

### 5.5 Static Member Functions

#### localHost

```cpp
static Address localHost();
```

Get localhost IPv4 address (127.0.0.1).

#### localHostIPv6

```cpp
static Address localHostIPv6();
```

Get localhost IPv6 address (::1).

#### makeAddress

```cpp
static Address makeAddress(bool use_ipv6 = false);
```

Create an empty Address object with the specified address family (IPv4 or IPv6). Useful for creating an address placeholder before calling `setAddress`.

#### parseFromHostname

```cpp
static std::vector<Address> parseFromHostname(const char* hostname, bool* ok = nullptr, int* err_cnt = nullptr);
```

Resolve hostname to multiple IP addresses.

#### parseFirstHostname

```cpp
static Address parseFirstHostname(const char* hostname, bool* ok = nullptr);
```

Resolve hostname to the first IP address.

---

## 6. OptionValue Struct

Flexible value container for socket options. Supports multiple data types through a union and type-safe access.

### 6.1 ValueType Enum

```cpp
enum ValueType : uint8_t {
    None,
    String,
    Int,
    UInt,
    Float,
    Custom
};
```

### 6.2 Members

```cpp
ValueType type;              // Current value type
int size;                    // Size of data (sizeof) — `unsigned int` on Unix
union Value {
    int         i;           // Integer value
    uint32_t    u;           // Unsigned integer value
    float       f;           // Floating point value
    char*       s;           // String value
    void*       v;           // Custom pointer value
} var;                       // Stored variable
```

### 6.3 Constructors

```cpp
OptionValue();                           // None type
OptionValue(int v);                      // Int type
OptionValue(uint32_t v);                 // UInt type
OptionValue(float v);                    // Float type
OptionValue(const char* v);              // String type
OptionValue(void* v, uint32_t size);     // Custom type
```

### 6.4 Member Functions

```cpp
void set(int v);
void set(uint32_t v);
void set(float v);
void set(const char* v);
void set(void* v, uint32_t len);
void unset();
```

### 6.5 Assignment and Comparison Operators

```cpp
OptionValue& operator=(int v);
OptionValue& operator=(uint32_t v);
OptionValue& operator=(float v);
OptionValue& operator=(const char* v);
OptionValue& operator=(std::nullptr_t);
OptionValue& operator=(const OptionValue& other);

bool operator==(const OptionValue& other) const;
bool operator!=(const OptionValue& other) const;
```

---

## 7. Socket Class

### 7.1 Class Overview

Cross-platform socket operation class. Supports TCP/UDP/SCTP protocols, connection management, data transmission, and socket option configuration.

### 7.2 Constructors

```cpp
Socket(SocketType type = SocketType::TCP, uint8_t msg_type = 0, uint8_t proto_no = 0);
Socket(Socket&& other) noexcept;
```

### 7.3 Copy Control

```cpp
Socket(const Socket&) = delete;
Socket& operator=(const Socket&) = delete;
Socket& operator=(Socket&& other) noexcept;
```

### 7.4 Configuration Methods

#### setLocalAddress (2 overloads)

```cpp
bool setLocalAddress(const char *address, uint16_t port, bool use_ipv6 = false);
bool setLocalAddress(Address &&address);
```

Returns `bool` indicating success (not `void`).

#### setLocalPort (2 overloads)

```cpp
bool setLocalPort(uint16_t port);
bool setLocalPort(PortProtocol port);
```

Returns `bool` indicating success. Has a `PortProtocol` overload.

#### setPeerAddress (2 overloads)

```cpp
bool setPeerAddress(const char *address, uint16_t port, bool use_ipv6 = false);
bool setPeerAddress(Address &&address);
```

Returns `bool` indicating success.

#### setPeerPort (2 overloads)

```cpp
bool setPeerPort(uint16_t port);
bool setPeerPort(PortProtocol port);
```

Returns `bool` indicating success. Has a `PortProtocol` overload.

#### setSocketType / setCustomSocketType

```cpp
bool setSocketType(SocketType type);
void setCustomSocketType(uint8_t type, uint8_t proto_no);
```

### 7.5 Connection Methods

#### connect (4 overloads — all with timeout parameter)

```cpp
bool connect(const char* address, uint16_t port, uint32_t timeout_ms = 0);
bool connect(const char* address, PortProtocol port, uint32_t timeout_ms = 0);
bool connect(Address &&address, uint32_t timeout_ms = 0);
bool connect(uint32_t timeout_ms = 0);   // Uses previously set peer address
```

**Note**: All connect overloads accept an optional `uint32_t timeout_ms = 0` parameter. `0` means no timeout (blocking mode).

#### bind (4 overloads)

```cpp
bool bind(const char* address, uint16_t port);
bool bind(const char* address, PortProtocol port);
bool bind(Address &&address);
bool bind();
```

#### listen (3 overloads)

```cpp
bool listen(uint16_t port, int max_connection_count);
bool listen(PortProtocol protocol_num, int max_connection_count);
bool listen(int max_connection_count);
```

#### accept (2 overloads)

```cpp
bool accept(Socket& socket);
Socket accept(bool* ok = nullptr);
```

#### close / shutdown

```cpp
bool close();
bool shutdown();
```

### 7.6 Data Transmission Methods

#### send

```cpp
bool send(const std::string &message, int *sended_length = nullptr);
bool send(const NetDatas &data, int *sended_length = nullptr);
```

#### recv — with src_addr and keep_addr parameters

```cpp
bool recv(NetDatas& data, size_t max_len, int* recv_len = nullptr, Address *src_addr = nullptr, bool keep_addr = true);
bool recv(std::string &msg, size_t max_len, int *recv_len = nullptr, Address *src_addr = nullptr, bool keep_addr = true);
```

**New parameters**:
- `src_addr` — If non-null, receives the sender's address (useful for UDP).
- `keep_addr` — When `true`, preserves `src_addr` for subsequent calls. Default `true`.

#### sendTo

```cpp
bool sendTo(const std::string &message, const Address& address, int* sended_length = nullptr);
bool sendTo(const NetDatas &message, const Address& address, int* sended_length = nullptr);
```

#### recvFrom — **DEPRECATED**

```cpp
API_DEPRECATED("Please use `Tiny::Net::Socket::recv()` function instead, it will be removed in next version!")
bool recvFrom(std::string& message, size_t max_length, const Address& address, int* received_length = nullptr);
API_DEPRECATED("Please use `Tiny::Net::Socket::recv()` function instead, it will be removed in next version!")
bool recvFrom(NetDatas& data, size_t max_length, const Address& address, int* received_length = nullptr);
```

> Use `recv()` with the `src_addr` parameter instead.

### 7.7 Socket Option Methods

#### setOption

```cpp
void setOption(SocketOption option, OptionValue value, bool *ok = nullptr);
void setOption(uint32_t option_id, OptionValue value, bool *ok = nullptr);
```

#### option

```cpp
OptionValue option(SocketOption option, bool *ok = nullptr) const;
OptionValue option(uint32_t option_id, bool *ok = nullptr) const;
```

### 7.8 Query Methods

```cpp
const Address& localAddress() const;
const Address& peerAddress() const;
SocketError lastError() const;
SocketType  type() const;
SocketState state() const;
uint32_t    errorSocketOptionID() const;
int         nativeErrorNo() const;
Handle      nativeHandle() const;
```

**`nativeHandle()`** — Returns the platform-specific raw socket handle (`uint64_t` on Windows, `int` on Unix). Useful when you need to call native socket APIs directly.

---

## 8. Advanced Extension (SocketAdv.hpp)

The advanced extension allows you to define **custom socket options** with your own setter/getter implementations. Include `<Net/SocketAdv.hpp>` only when you need this functionality — it is **not required** for normal use.

```cpp
#include "Net/SocketAdv.hpp"
```

### 8.1 Type Aliases

```cpp
namespace Tiny::Net::Advanced {
    using Setter = std::function<bool(Handle, uint32_t, const OptionValue &)>;
    using Getter = std::function<bool(Handle, uint32_t, OptionValue &)>;
}
```

### 8.2 Register a Handler for a Standard SocketOption

```cpp
namespace Tiny::Net::Advanced {
    bool setSocketOption(SocketOption option,
                         const Setter &setter,
                         const Getter &getter);
}
```

Replaces the internal handler for a built-in `SocketOption` enum value with your custom implementation. Returns `true` on success.

### 8.3 Register a Custom Option

```cpp
namespace Tiny::Net::Advanced {
    void setCustomSocketOption(uint32_t option_id,
                               const Setter &setter,
                               const Getter &getter);
}
```

Register a completely new option identified by a custom `uint32_t` ID.

### 8.4 Remove a Custom Option

```cpp
bool removeCustomSocketOption(uint32_t option_id);
```

### 8.5 Direct Value Operations on a Specific Socket Handle

```cpp
bool getValueFromCustomOption(uint32_t option_id, OptionValue& value, Handle socket);
bool setValueFromCustomOption(uint32_t option_id, const OptionValue& value, Handle socket);
```

These bypass the `Socket` class and operate directly on a raw platform handle.

### 8.6 Advanced Example

```cpp
#include "Net/SocketAdv.hpp"

// Register a custom socket option handler
Tiny::Net::Advanced::setCustomSocketOption(
    10001,
    // Setter
    [](Tiny::Net::Handle handle, uint32_t opt_id, const Tiny::Net::OptionValue& val) -> bool {
        // Custom set logic using native socket APIs
        return true;
    },
    // Getter
    [](Tiny::Net::Handle handle, uint32_t opt_id, Tiny::Net::OptionValue& val) -> bool {
        // Custom get logic
        return true;
    }
);

// Now use the custom option through any Socket instance
Tiny::Net::Socket sock;
sock.setOption(10001, 42);
```

---

## 9. Free Functions

```cpp
int getLastSystemError(std::string* info = nullptr);
std::string getSystemErrorByErrno(int err_no);
const char* getSocketErrorName(SocketError err);
```

---

## 10. Usage Examples

### 10.1 TCP Client with Timeout

```cpp
#include "Net/Socket.hpp"
#include <iostream>

int main() {
    Tiny::Net::Socket socket(Tiny::Net::SocketType::TCP);

    // connect with 5-second timeout
    if (socket.connect("127.0.0.1", 8080, 5000)) {
        std::cout << "Connected" << std::endl;
        socket.send("Hello");

        std::string response;
        Tiny::Net::Address sender;
        if (socket.recv(response, 1024, nullptr, &sender)) {
            std::cout << "Received: " << response << std::endl;
        }
        socket.close();
    } else {
        std::cout << "Error: " << Tiny::Net::getSocketErrorName(socket.lastError()) << std::endl;
    }
    return 0;
}
```

### 10.2 TCP Server

```cpp
Tiny::Net::Socket server(Tiny::Net::SocketType::TCP);
server.setOption(Tiny::Net::SocketOption::ReuseAddr, 1);

if (server.bind("0.0.0.0", 8080) && server.listen(10)) {
    while (true) {
        Tiny::Net::Socket client = server.accept();
        if (client.state() == Tiny::Net::SocketState::Connected) {
            // handle client...
            client.close();
        }
    }
    server.close();
}
```

### 10.3 UDP with Source Address

```cpp
Tiny::Net::Socket sock(Tiny::Net::SocketType::UDP);
sock.bind("0.0.0.0", 9000);

std::string buffer;
Tiny::Net::Address sender;
if (sock.recv(buffer, 1024, nullptr, &sender)) {
    std::cout << "From " << sender.toString() << ": " << buffer << std::endl;
}
```

---

## 11. Notes

### 11.1 Thread Safety

Socket objects are **not thread-safe**. Use separate socket instances in each thread.

### 11.2 Resource Management

Socket class prohibits copying — use move semantics for transfer. The destructor automatically closes the socket handle.

### 11.3 Native Socket Access

`nativeHandle()` returns the platform socket handle. Use it to call native Winsock2 or Berkeley socket APIs for features not covered by this module.

### 11.4 Socket State Transitions

Socket states progress as: `Unused → Closed → Bound → Connecting → Connected → Closing → Shutdown` (client) or `Unused → Closed → Bound → Listening → Closing → Shutdown` (server). The `ParsingAddress` state is deprecated and never actually used.
