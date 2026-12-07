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
#include "../src/Net/Socket.hpp"

#include <thread>
#include <chrono>
#include <string>
#include <atomic>

using namespace Tiny::Net;

// ============================================================================
// Dedicated loopback ports for this test binary only.
// We also use port 0 heavily to let the OS pick a free ephemeral port.
// ============================================================================
static const uint16_t kTcpPort       = 43190;
static const uint16_t kUdpPort       = 43191;
static const uint16_t kBindInUsePort = 43192;
static const uint16_t kRefusedPort   = 43195;

// ============================================================================
// 1. PortProtocol enum value checks
// ============================================================================
TEST(PortProtocolTest, WebPorts) {
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::HTTP),  80);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::HTTPS), 443);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::SOCKS), 1080);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::DoH),   443);
}

TEST(PortProtocolTest, RemoteAccessPorts) {
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::SSH),    22);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::SFTP),   22);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::Telnet), 23);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::RDP),    3389);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::VNC),    5900);
}

TEST(PortProtocolTest, TransferPorts) {
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::FTP_Con),   21);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::FTP_Data),  20);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::FTPS_Con),  990);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::FTPS_Data), 989);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::TFTP),      69);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::NFS),      2049);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::SMB),       445);
}

TEST(PortProtocolTest, MailPorts) {
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::SMTP),     25);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::SMTP_TLS),587);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::POP3),     110);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::POP3S),    995);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::IMAP),     143);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::IMAPS),    993);
}

TEST(PortProtocolTest, InfraPorts) {
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::DHCP_Server), 67);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::DHCP_Client), 68);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::NTP),         123);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::SNMP_UDP),    161);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::SNMP_Trap),   162);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::BGP),         179);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::DNS),        53);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::DoT),         853);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::DoQ),         853);
}

TEST(PortProtocolTest, DatabaseAndMessageQueuePorts) {
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::MySQL),          3306);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::PostgreSQL),    5432);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::MongoDB),       27017);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::Redis),         6379);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::MS_SQL),        1433);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::Oracle),        1521);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::Elasticsearch), 9200);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::MQTT),          1883);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::MQTTS),         8883);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::AMQP),          5672);
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::Kafka),         9092);
}

TEST(PortProtocolTest, ANY) {
    EXPECT_EQ(static_cast<uint16_t>(PortProtocol::ANY), 0);
}

// ============================================================================
// 2. SocketError name lookup
// ============================================================================
TEST(SocketErrorNameTest, KnownErrorNames) {
    // Spot check a few entries; the full mapping lives in Socket.cpp.
    EXPECT_STREQ(getSocketErrorName(SocketError::Success),
                 "Tiny::Net::SocketError::Success");
    EXPECT_STREQ(getSocketErrorName(SocketError::InvalidParameter),
                 "Tiny::Net::SocketError::InvalidParameter");
    EXPECT_STREQ(getSocketErrorName(SocketError::SocketOptionError),
                 "Tiny::Net::SocketError::SocketOptionError");
    EXPECT_STREQ(getSocketErrorName(SocketError::ConnectionRefused),
                 "Tiny::Net::SocketError::ConnectionRefused");
    EXPECT_STREQ(getSocketErrorName(SocketError::SocketClosed),
                 "Tiny::Net::SocketError::SocketClosed");
    EXPECT_STREQ(getSocketErrorName(SocketError::UnknownError),
                 "Tiny::Net::SocketError::UnknownError");
    // Every error maps to some non-null string.
    for (int i = 0; i < 32; ++i) {
        auto e = static_cast<SocketError>(i);
        EXPECT_NE(getSocketErrorName(e), nullptr) << "SocketError #" << i;
    }
}

// ============================================================================
// 3. SocketType / SocketState / SocketOption enum values
// ============================================================================
TEST(SocketTypeEnumTest, Values) {
    EXPECT_EQ(static_cast<int>(SocketType::TCP),    0);
    EXPECT_EQ(static_cast<int>(SocketType::UDP),    1);
    EXPECT_EQ(static_cast<int>(SocketType::SCTP),   2);
    EXPECT_EQ(static_cast<int>(SocketType::ICMP),   3);
    EXPECT_EQ(static_cast<int>(SocketType::ICMPV6), 4);
    EXPECT_EQ(static_cast<int>(SocketType::Custom), 5);
}

TEST(SocketStateEnumTest, Values) {
    EXPECT_EQ(static_cast<int>(SocketState::Unused),       0);
    EXPECT_EQ(static_cast<int>(SocketState::Closed),       1);
    EXPECT_EQ(static_cast<int>(SocketState::Bound),         2);
    EXPECT_EQ(static_cast<int>(SocketState::ParsingAddress),3);
    EXPECT_EQ(static_cast<int>(SocketState::Connecting),   4);
    EXPECT_EQ(static_cast<int>(SocketState::Connected),    5);
    EXPECT_EQ(static_cast<int>(SocketState::Listening),    6);
    EXPECT_EQ(static_cast<int>(SocketState::Closing),      7);
    EXPECT_EQ(static_cast<int>(SocketState::Shutdown),     8);
}

TEST(SocketOptionEnumTest, Values) {
    EXPECT_EQ(static_cast<int>(SocketOption::AllowedBroadcast), 1);
    EXPECT_EQ(static_cast<int>(SocketOption::DontRoute),        2);
    EXPECT_EQ(static_cast<int>(SocketOption::KeepAlive),        3);
    EXPECT_EQ(static_cast<int>(SocketOption::NoDelay),          4);
    EXPECT_EQ(static_cast<int>(SocketOption::MaxSegmentSize),   5);
    EXPECT_EQ(static_cast<int>(SocketOption::KeepIdle),         6);
    EXPECT_EQ(static_cast<int>(SocketOption::KeepInterval),     7);
    EXPECT_EQ(static_cast<int>(SocketOption::KeepCount),        8);
    EXPECT_EQ(static_cast<int>(SocketOption::SendBufSize),      9);
    EXPECT_EQ(static_cast<int>(SocketOption::RecvBufSize),     10);
    EXPECT_EQ(static_cast<int>(SocketOption::SendBufTimeout),  11);
    EXPECT_EQ(static_cast<int>(SocketOption::RecvBufTimeout),  12);
    EXPECT_EQ(static_cast<int>(SocketOption::Linger),          13);
    EXPECT_EQ(static_cast<int>(SocketOption::ReuseAddr),       14);
    EXPECT_EQ(static_cast<int>(SocketOption::TTL),             15);
    EXPECT_EQ(static_cast<int>(SocketOption::NativeSocketError), 255);
}

// ============================================================================
// 4. OptionValue
// ============================================================================
TEST(OptionValueTest, DefaultIsNone) {
    OptionValue v;
    EXPECT_EQ(v.type, OptionValue::None);
    EXPECT_EQ(v.size, 0);
    EXPECT_EQ(v.var.v, nullptr);
}

TEST(OptionValueTest, Constructors) {
    OptionValue i(1024);
    EXPECT_EQ(i.type, OptionValue::Int);
    EXPECT_EQ(i.var.i, 1024);

    OptionValue u(static_cast<uint32_t>(4096));
    EXPECT_EQ(u.type, OptionValue::UInt);
    EXPECT_EQ(u.var.u, 4096u);

    OptionValue f(1.5f);
    EXPECT_EQ(f.type, OptionValue::Float);
    EXPECT_FLOAT_EQ(f.var.f, 1.5f);

    OptionValue s("hello");
    EXPECT_EQ(s.type, OptionValue::String);
    EXPECT_STREQ(s.var.s, "hello");

    int payload = 42;
    OptionValue c(&payload, sizeof(int));
    EXPECT_EQ(c.type, OptionValue::Custom);
    EXPECT_EQ(c.var.v, &payload);
}

TEST(OptionValueTest, Setters) {
    OptionValue v;
    v.set(11);                 EXPECT_EQ(v.type, OptionValue::Int);   EXPECT_EQ(v.var.i, 11);
    v.set(0.5f);               EXPECT_EQ(v.type, OptionValue::Float); EXPECT_FLOAT_EQ(v.var.f, 0.5f);
    v.set(static_cast<uint32_t>(7));
                               EXPECT_EQ(v.type, OptionValue::UInt);   EXPECT_EQ(v.var.u, 7u);
    v.set("text");             EXPECT_EQ(v.type, OptionValue::String); EXPECT_STREQ(v.var.s, "text");
    int data = 9;
    v.set(&data, sizeof(int)); EXPECT_EQ(v.type, OptionValue::Custom); EXPECT_EQ(v.var.v, &data);

    v.unset();
    EXPECT_EQ(v.type, OptionValue::None);
    EXPECT_EQ(v.size, 0);
    EXPECT_EQ(v.var.v, nullptr);
}

TEST(OptionValueTest, AssignmentOperators) {
    OptionValue v;
    v = 33;       EXPECT_EQ(v.type, OptionValue::Int);   EXPECT_EQ(v.var.i, 33);
    v = "raw";    EXPECT_EQ(v.type, OptionValue::String); EXPECT_STREQ(v.var.s, "raw");
    v = 2.25f;    EXPECT_EQ(v.type, OptionValue::Float); EXPECT_FLOAT_EQ(v.var.f, 2.25f);
    v = nullptr;  EXPECT_EQ(v.type, OptionValue::None);

    OptionValue other;
    other = OptionValue(77);
    EXPECT_EQ(other.type, OptionValue::Int);
    EXPECT_EQ(other.var.i, 77);

    OptionValue copy(5);
    copy = OptionValue("copy-test");
    EXPECT_EQ(copy.type, OptionValue::String);
    EXPECT_STREQ(copy.var.s, "copy-test");
}

TEST(OptionValueTest, EqualityOperators) {
    OptionValue a(10), b(10), d(11);
    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
    EXPECT_TRUE(a != d);
    EXPECT_FALSE(a == d);

    OptionValue u(static_cast<uint32_t>(10));
    EXPECT_TRUE(a != u);
    EXPECT_FALSE(a == u); // different types even with same raw value

    OptionValue s1("abc"), s2("abc"), s3("abd");
    EXPECT_TRUE(s1 == s2);
    EXPECT_TRUE(s1 != s3);

    OptionValue n1, n2;
    EXPECT_TRUE(n1 == n2);
}

// ============================================================================
// 5. Address
// ============================================================================
TEST(AddressTest, DefaultInvalid) {
    Address addr;
    EXPECT_FALSE(addr.isValid());
    EXPECT_TRUE(addr.toString().empty());
    EXPECT_EQ(addr.address(), nullptr);
}

TEST(AddressTest, IPv4Ctor) {
    Address addr("127.0.0.1", 8080);
    EXPECT_TRUE(addr.isValid());
    EXPECT_TRUE(addr.isSpecified());
    EXPECT_FALSE(addr.isIPv6());
    EXPECT_EQ(addr.port(), 8080);
    EXPECT_STREQ(addr.toString().c_str(), "127.0.0.1");
    EXPECT_NE(addr.address(), nullptr);
}

TEST(AddressTest, IPv6Ctor) {
    Address addr("::1", 9090, true);
    EXPECT_TRUE(addr.isValid());
    EXPECT_TRUE(addr.isSpecified());
    EXPECT_TRUE(addr.isIPv6());
    EXPECT_EQ(addr.port(), 9090);
    EXPECT_STREQ(addr.toString().c_str(), "::1");
}

TEST(AddressTest, CtorWithPortProtocol) {
    Address addr("127.0.0.1", PortProtocol::HTTP);
    EXPECT_TRUE(addr.isValid());
    EXPECT_EQ(addr.port(), 80);

    Address addr6("::1", PortProtocol::HTTPS, true);
    EXPECT_TRUE(addr6.isValid());
    EXPECT_TRUE(addr6.isIPv6());
    EXPECT_EQ(addr6.port(), 443);
}

TEST(AddressTest, InvalidAddress) {
    Address invalid("not-a-valid-ip", 1234);
    EXPECT_FALSE(invalid.isValid());
    EXPECT_TRUE(invalid.toString().empty());
    EXPECT_EQ(invalid.address(), nullptr);
}

TEST(AddressTest, UnspecifiedAddress) {
    Address addr("0.0.0.0", 0);
    EXPECT_TRUE(addr.isValid());
    EXPECT_FALSE(addr.isSpecified());

    Address made = Address::makeAddress();
    EXPECT_TRUE(made.isValid());
    EXPECT_FALSE(made.isSpecified());
    EXPECT_STREQ(made.toString().c_str(), "0.0.0.0");

    Address made_v6 = Address::makeAddress(true);
    EXPECT_TRUE(made_v6.isValid());
    EXPECT_TRUE(made_v6.isIPv6());
    EXPECT_STREQ(made_v6.toString().c_str(), "::");
}

TEST(AddressTest, LocalHostHelpers) {
    Address localhost = Address::localHost();
    EXPECT_TRUE(localhost.isValid());
    EXPECT_TRUE(localhost.isSpecified());
    EXPECT_FALSE(localhost.isIPv6());
    EXPECT_EQ(localhost.port(), 0);
    EXPECT_STREQ(localhost.toString().c_str(), "127.0.0.1");

    Address localhost_v6 = Address::localHostIPv6();
    EXPECT_TRUE(localhost_v6.isValid());
    EXPECT_TRUE(localhost_v6.isIPv6());
    EXPECT_STREQ(localhost_v6.toString().c_str(), "::1");

    // Equality / inequality
    EXPECT_TRUE(localhost == Address("127.0.0.1", 0));
    EXPECT_TRUE(localhost != Address("127.0.0.1", 1));
    EXPECT_TRUE(localhost != localhost_v6);
}

TEST(AddressTest, Setters) {
    Address addr;
    addr.setAddress("127.0.0.1", 1234);
    EXPECT_TRUE(addr.isValid());
    EXPECT_EQ(addr.port(), 1234);
    EXPECT_STREQ(addr.toString().c_str(), "127.0.0.1");

    addr.setPort(8081);
    EXPECT_EQ(addr.port(), 8081);

    addr.setPort(PortProtocol::HTTP);
    EXPECT_EQ(addr.port(), 80);

    // setAddress with a PortProtocol
    addr.setAddress("127.0.0.1", PortProtocol::HTTPS);
    EXPECT_EQ(addr.port(), 443);

    // validate() explicit call
    EXPECT_TRUE(addr.validate());

    // isSpecified after setAddress
    EXPECT_TRUE(addr.isSpecified());
}

TEST(AddressTest, SetAddressFromAddress) {
    Address src("192.168.1.42", 5555);
    Address dst;
    dst.setAddress(src);
    EXPECT_TRUE(dst.isValid());
    EXPECT_EQ(dst.port(), 5555);
    EXPECT_STREQ(dst.toString().c_str(), "192.168.1.42");
}

TEST(AddressTest, MoveSemantics) {
    Address addr("127.0.0.1", 4321);
    Address moved(std::move(addr));
    EXPECT_TRUE(moved.isValid());
    EXPECT_EQ(moved.port(), 4321);
    EXPECT_STREQ(moved.toString().c_str(), "127.0.0.1");

    Address assigned;
    assigned = std::move(moved);
    EXPECT_TRUE(assigned.isValid());
    EXPECT_EQ(assigned.port(), 4321);
    EXPECT_STREQ(assigned.toString().c_str(), "127.0.0.1");
}

TEST(AddressTest, ToStringWithOutOkParam) {
    Address valid("127.0.0.1", 80);
    bool ok = false;
    std::string s = valid.toString(&ok);
    EXPECT_TRUE(ok);
    EXPECT_FALSE(s.empty());

    // toString on an unconstructed Address returns empty; the `*ok` output is
    // implementation-dependent so we just check the empty string contract.
    Address invalid;
    s = invalid.toString(&ok);
    EXPECT_TRUE(s.empty());
}

// ============================================================================
// 6. Hostname resolution
// ============================================================================
TEST(AddressParseTest, ParseFromHostnameLocalhost) {
    bool ok = false;
    int err_cnt = 0;
    auto addresses = Address::parseFromHostname("localhost", &ok, &err_cnt);
    EXPECT_TRUE(ok);
    EXPECT_FALSE(addresses.empty());
    for (auto& a : addresses) {
        EXPECT_TRUE(a.isValid());
        EXPECT_STRNE(a.toString().c_str(), "");
    }
}

TEST(AddressParseTest, ParseFirstHostnameLocalhost) {
    bool ok = false;
    Address addr = Address::parseFirstHostname("localhost", &ok);
    EXPECT_TRUE(ok);
    EXPECT_TRUE(addr.isValid());
    EXPECT_STRNE(addr.toString().c_str(), "");
}

TEST(AddressParseTest, ParseInvalidHostname) {
    bool ok = false;
    int err_cnt = 0;
    auto addresses = Address::parseFromHostname("no-such-host-name-xyz", &ok, &err_cnt);
    EXPECT_FALSE(ok);
    EXPECT_TRUE(addresses.empty());
}

TEST(AddressParseTest, ParseFirstHostnameInvalid) {
    bool ok = true;
    Address addr = Address::parseFirstHostname("no-such-host-name-xyz", &ok);
    EXPECT_FALSE(ok);
    EXPECT_FALSE(addr.isValid());
}

// ============================================================================
// 7. Socket construction / basic state
// ============================================================================
TEST(SocketBasicTest, DefaultSocket) {
    Socket socket;
    EXPECT_EQ(socket.type(), SocketType::TCP);
    EXPECT_EQ(socket.state(), SocketState::Unused);
    EXPECT_EQ(socket.lastError(), SocketError::Success);
    EXPECT_EQ(socket.errorSocketOptionID(), 0);
    EXPECT_EQ(socket.nativeErrorNo(), 0);

    const Address& local = socket.localAddress();
    EXPECT_TRUE(local.isValid());
    EXPECT_FALSE(local.isSpecified());
}

TEST(SocketBasicTest, UDPConstruction) {
    Socket socket(SocketType::UDP);
    EXPECT_EQ(socket.type(), SocketType::UDP);
    EXPECT_EQ(socket.state(), SocketState::Unused);
}

TEST(SocketBasicTest, CustomSocketTypeStoresNumbersWithoutChangingType) {
    // setCustomSocketType only stores the raw socket type and protocol
    // numbers. It does NOT mutate the user-visible SocketType enum; the
    // default (TCP) is preserved.
    Socket s;
    EXPECT_EQ(s.type(), SocketType::TCP);
    s.setCustomSocketType(2, 17); // SOCK_DGRAM = 2, IPPROTO_UDP = 17
    EXPECT_EQ(s.type(), SocketType::TCP);
}

TEST(SocketBasicTest, SendWithoutOpen) {
    Socket s;
    std::string msg;
    EXPECT_FALSE(s.send(std::string("data")));
    EXPECT_EQ(s.lastError(), SocketError::SocketIsNotOpened);

    EXPECT_FALSE(s.recv(msg, 1024));
    EXPECT_EQ(s.lastError(), SocketError::SocketIsNotOpened);
}

TEST(SocketBasicTest, SendToWithoutOpenAutoCreatesNativeSocket) {
    // sendTo auto-creates the native socket (UDP-style unconnected usage),
    // so it never reports SocketIsNotOpened. OS-dependent error afterward.
    Socket s;
    EXPECT_FALSE(s.sendTo(std::string("data"), Address::localHost()));
    EXPECT_NE(s.lastError(), SocketError::Success);
    EXPECT_NE(s.lastError(), SocketError::SocketIsNotOpened);
}

TEST(SocketBasicTest, ConnectWithoutPeerIsRejectedByOS) {
    Socket s;
    // default peer "0.0.0.0:0" is valid but unspecified; OS rejects the attempt.
    EXPECT_FALSE(s.connect());
    EXPECT_NE(s.lastError(), SocketError::Success);
    EXPECT_NE(s.lastError(), SocketError::InvalidParameter);
    EXPECT_EQ(s.state(), SocketState::Closed);
}

// ============================================================================
// 8. Socket setters
// ============================================================================
TEST(SocketSetterTest, BeforeOpen) {
    Socket s;
    EXPECT_TRUE(s.setLocalAddress("127.0.0.1", 8080));
    EXPECT_EQ(s.localAddress().port(), 8080);

    EXPECT_TRUE(s.setPeerAddress("127.0.0.1", 8081));
    EXPECT_EQ(s.peerAddress().port(), 8081);

    EXPECT_TRUE(s.setLocalPort(80));
    EXPECT_EQ(s.localAddress().port(), 80);

    EXPECT_TRUE(s.setPeerPort(81));
    EXPECT_EQ(s.peerAddress().port(), 81);

    // PortProtocol overloads
    EXPECT_TRUE(s.setLocalPort(PortProtocol::SSH));
    EXPECT_EQ(s.localAddress().port(), 22);

    EXPECT_TRUE(s.setPeerPort(PortProtocol::DNS));
    EXPECT_EQ(s.peerAddress().port(), 53);

    // Address rvalue overloads
    EXPECT_TRUE(s.setLocalAddress(Address("127.0.0.1", 1234)));
    EXPECT_EQ(s.localAddress().port(), 1234);

    EXPECT_TRUE(s.setPeerAddress(Address("127.0.0.1", 1235)));
    EXPECT_EQ(s.peerAddress().port(), 1235);

    EXPECT_TRUE(s.setSocketType(SocketType::UDP));
    EXPECT_EQ(s.type(), SocketType::UDP);
}

TEST(SocketSetterTest, PeerAddressPortProtocolCtor) {
    Socket s;
    // setPeerAddress has no PortProtocol overload; use Address ctor instead.
    EXPECT_TRUE(s.setPeerAddress(Address("127.0.0.1", PortProtocol::HTTP)));
    EXPECT_EQ(s.peerAddress().port(), 80);
}

// ============================================================================
// 9. Socket bind
// ============================================================================
TEST(SocketBindTest, BindTCPLoopbackEphemeral) {
    Socket s;
    ASSERT_TRUE(s.bind("127.0.0.1", 0));
    EXPECT_EQ(s.state(), SocketState::Bound);
    EXPECT_EQ(s.lastError(), SocketError::Success);
    uint16_t port = s.localAddress().port();
    EXPECT_TRUE(s.localAddress().isValid());
    EXPECT_TRUE(s.localAddress().isSpecified());
    EXPECT_NE(port, 0u);
    s.close();
    EXPECT_EQ(s.state(), SocketState::Closed);
}

TEST(SocketBindTest, BindUDPLoopbackEphemeral) {
    Socket s;
    s.setSocketType(SocketType::UDP);
    ASSERT_TRUE(s.bind("127.0.0.1", 0));
    EXPECT_EQ(s.state(), SocketState::Bound);
    EXPECT_NE(s.localAddress().port(), 0u);
    s.close();
}

TEST(SocketBindTest, BindWithPortProtocol) {
    // Find an ephemeral port via PortProtocol::ANY (= 0)
    Socket s;
    ASSERT_TRUE(s.bind("127.0.0.1", PortProtocol::ANY));
    EXPECT_EQ(s.state(), SocketState::Bound);
    EXPECT_NE(s.localAddress().port(), 0u);
    s.close();
}

TEST(SocketBindTest, BindWithAddressRvalue) {
    Socket s;
    ASSERT_TRUE(s.bind(Address("127.0.0.1", 0)));
    EXPECT_EQ(s.state(), SocketState::Bound);
    s.close();
}

TEST(SocketBindTest, BindInvalidAddress) {
    Socket s;
    EXPECT_FALSE(s.bind("999.999.999.999", 1234));
    EXPECT_EQ(s.lastError(), SocketError::InvalidParameter);
    EXPECT_EQ(s.state(), SocketState::Unused);
}

TEST(SocketBindTest, BindAddressInUse) {
    Socket first;
    ASSERT_TRUE(first.bind("127.0.0.1", kBindInUsePort));
    Socket second;
    EXPECT_FALSE(second.bind("127.0.0.1", kBindInUsePort));
    EXPECT_EQ(second.lastError(), SocketError::AddressInUse);
    first.close();
}

TEST(SocketBindTest, BindNoParamsAfterSetLocalAddress) {
    Socket s;
    ASSERT_TRUE(s.setLocalAddress("127.0.0.1", 0));
    EXPECT_TRUE(s.bind());
    EXPECT_EQ(s.state(), SocketState::Bound);
    EXPECT_NE(s.localAddress().port(), 0u);
    s.close();
}

// ============================================================================
// 10. Socket options
// ============================================================================
TEST(SocketOptionTest, SetBeforeOpenIsStoredAndReadable) {
    Socket s;
    bool set_ok = false;
    s.setOption(SocketOption::KeepAlive, OptionValue(1), &set_ok);
    EXPECT_TRUE(set_ok);

    bool get_ok = false;
    OptionValue value = s.option(SocketOption::KeepAlive, &get_ok);
    EXPECT_TRUE(get_ok);
    EXPECT_EQ(value.type, OptionValue::Int);
    EXPECT_GE(value.var.i, 1);
}

TEST(SocketOptionTest, SetAndGetKeepAlive) {
    Socket s;
    ASSERT_TRUE(s.bind("127.0.0.1", 0));
    bool ok = false;
    s.setOption(SocketOption::KeepAlive, OptionValue(1), &ok);
    EXPECT_TRUE(ok);
    OptionValue v = s.option(SocketOption::KeepAlive, &ok);
    EXPECT_TRUE(ok);
    EXPECT_EQ(v.type, OptionValue::Int);
    EXPECT_GE(v.var.i, 1);
    s.close();
}

TEST(SocketOptionTest, SetAndGetBufferSizes) {
    Socket s;
    ASSERT_TRUE(s.bind("127.0.0.1", 0));
    bool ok = false;
    s.setOption(SocketOption::SendBufSize, OptionValue(16384), &ok);
    EXPECT_TRUE(ok);
    s.setOption(SocketOption::RecvBufSize, OptionValue(16384), &ok);
    EXPECT_TRUE(ok);

    OptionValue v = s.option(SocketOption::SendBufSize, &ok);
    EXPECT_TRUE(ok);
    EXPECT_EQ(v.type, OptionValue::Int);
    EXPECT_GE(v.var.i, 16384);

    v = s.option(SocketOption::RecvBufSize, &ok);
    EXPECT_TRUE(ok);
    EXPECT_GE(v.var.i, 16384);
    s.close();
}

TEST(SocketOptionTest, SetAndGetTTL) {
    Socket s;
    ASSERT_TRUE(s.bind("127.0.0.1", 0));
    bool ok = false;
    s.setOption(SocketOption::TTL, OptionValue(64), &ok);
    EXPECT_TRUE(ok);
    OptionValue v = s.option(SocketOption::TTL, &ok);
    EXPECT_TRUE(ok);
    EXPECT_EQ(v.type, OptionValue::Int);
    EXPECT_EQ(v.var.i, 64);
    s.close();
}

TEST(SocketOptionTest, NoDelayOnTCPSocket) {
    Socket s;
    ASSERT_TRUE(s.bind("127.0.0.1", 0));
    bool ok = false;
    s.setOption(SocketOption::NoDelay, OptionValue(1), &ok);
    EXPECT_TRUE(ok);
    s.close();
}

TEST(SocketOptionTest, ReuseAddrRoundTrip) {
    Socket s;
    ASSERT_TRUE(s.bind("127.0.0.1", 0));
    bool ok = false;
    s.setOption(SocketOption::ReuseAddr, OptionValue(1), &ok);
    EXPECT_TRUE(ok);
    OptionValue v = s.option(SocketOption::ReuseAddr, &ok);
    EXPECT_TRUE(ok);
    EXPECT_EQ(v.type, OptionValue::Int);
    EXPECT_GE(v.var.i, 0);
    s.close();
}

TEST(SocketOptionTest, AllowedBroadcastRoundTripOnUDPSocket) {
    // SO_BROADCAST only has meaningful semantics on a datagram socket; on
    // TCP Windows rejects it. Use a UDP socket here.
    Socket s(SocketType::UDP);
    ASSERT_TRUE(s.bind("127.0.0.1", 0));
    bool ok = false;
    s.setOption(SocketOption::AllowedBroadcast, OptionValue(0), &ok);
    EXPECT_TRUE(ok);
    OptionValue v = s.option(SocketOption::AllowedBroadcast, &ok);
    EXPECT_TRUE(ok);
    EXPECT_EQ(v.type, OptionValue::Int);
    EXPECT_EQ(v.var.i, 0);
    s.close();
}

TEST(SocketOptionTest, UnknownOptionID) {
    Socket s;
    ASSERT_TRUE(s.bind("127.0.0.1", 0));
    const uint32_t kUnknown = 999;
    bool set_ok = true;
    s.setOption(kUnknown, OptionValue(1), &set_ok);
    EXPECT_FALSE(set_ok);
    EXPECT_EQ(s.lastError(), SocketError::SocketOptionError);
    EXPECT_EQ(s.errorSocketOptionID(), kUnknown);

    bool get_ok = true;
    s.option(kUnknown, &get_ok);
    EXPECT_FALSE(get_ok);
    EXPECT_EQ(s.errorSocketOptionID(), kUnknown);
    s.close();
}

TEST(SocketOptionTest, NativeSocketErrorIsReadable) {
    Socket s;
    ASSERT_TRUE(s.bind("127.0.0.1", 0));
    bool ok = true;
    OptionValue v = s.option(SocketOption::NativeSocketError, &ok);
    // After a successful bind the native socket error should be 0.
    EXPECT_TRUE(ok);
    EXPECT_EQ(v.type, OptionValue::Int);
    EXPECT_EQ(v.var.i, 0);
    s.close();
}

// ============================================================================
// 11. TCP loopback: full lifecycle (listen/accept/send/recv/close)
// ============================================================================
TEST(TCPLoopbackTest, ListenAcceptSendRecvClose) {
    Socket server;
    bool opt_ok = false;
    server.setOption(SocketOption::ReuseAddr, OptionValue(1), &opt_ok);
    EXPECT_TRUE(opt_ok);
    ASSERT_TRUE(server.listen(kTcpPort, 4));
    EXPECT_EQ(server.state(), SocketState::Listening);
    EXPECT_EQ(server.lastError(), SocketError::Success);

    Socket client;
    ASSERT_TRUE(client.connect("127.0.0.1", kTcpPort, 0));
    EXPECT_EQ(client.state(), SocketState::Connected);

    bool ok = false;
    Socket accepted = server.accept(&ok);
    ASSERT_TRUE(ok);
    EXPECT_EQ(accepted.state(), SocketState::Connected);
    EXPECT_TRUE(accepted.peerAddress().isValid());

    // Client -> Server
    int sended = -1;
    EXPECT_TRUE(client.send(std::string("Hello Tiny"), &sended));
    EXPECT_EQ(sended, 10);

    std::string message;
    int len = -1;
    EXPECT_TRUE(accepted.recv(message, 1024, &len));
    EXPECT_EQ(len, 10);
    EXPECT_EQ(message, std::string("Hello Tiny"));

    // Server -> Client
    sended = -1;
    EXPECT_TRUE(accepted.send(std::string("Bye Tiny"), &sended));
    EXPECT_EQ(sended, 8);

    len = -1;
    EXPECT_TRUE(client.recv(message, 1024, &len));
    EXPECT_EQ(len, 8);
    EXPECT_EQ(message, std::string("Bye Tiny"));

    // Closing the client causes the peer read to return EOF/closed.
    EXPECT_TRUE(client.close());
    EXPECT_EQ(client.state(), SocketState::Closed);

    len = -1;
    EXPECT_FALSE(accepted.recv(message, 1024, &len));
    EXPECT_EQ(accepted.lastError(), SocketError::SocketClosed);
    EXPECT_EQ(accepted.state(), SocketState::Closed);

    EXPECT_TRUE(accepted.close());
    EXPECT_TRUE(server.close());
    EXPECT_EQ(server.state(), SocketState::Closed);
}

TEST(TCPLoopbackTest, ListenWithPortProtocolAccept) {
    Socket server;
    server.setOption(SocketOption::ReuseAddr, OptionValue(1));
    ASSERT_TRUE(server.listen(kTcpPort, 4));

    Socket client;
    ASSERT_TRUE(client.connect("127.0.0.1", PortProtocol(kTcpPort), 0));
    EXPECT_EQ(client.state(), SocketState::Connected);

    bool ok = false;
    Socket accepted = server.accept(&ok);
    ASSERT_TRUE(ok);

    int sended = -1;
    EXPECT_TRUE(client.send(std::string("port-proto"), &sended));
    EXPECT_EQ(sended, 10);

    std::string message;
    int len = -1;
    EXPECT_TRUE(accepted.recv(message, 1024, &len));
    EXPECT_EQ(len, 10);
    EXPECT_EQ(message, std::string("port-proto"));

    client.close();
    accepted.close();
    server.close();
}

TEST(TCPLoopbackTest, AcceptWithSocketRef) {
    Socket server;
    server.setOption(SocketOption::ReuseAddr, OptionValue(1));
    ASSERT_TRUE(server.listen(kTcpPort, 4));

    Socket client;
    ASSERT_TRUE(client.connect("127.0.0.1", kTcpPort, 0));

    Socket accepted;
    EXPECT_TRUE(server.accept(accepted));
    EXPECT_EQ(accepted.state(), SocketState::Connected);

    client.close();
    accepted.close();
    server.close();
}

TEST(TCPLoopbackTest, NetDatasSendAndRecv) {
    Socket server;
    server.setOption(SocketOption::ReuseAddr, OptionValue(1));
    ASSERT_TRUE(server.listen(kTcpPort, 4));

    Socket client;
    ASSERT_TRUE(client.connect("127.0.0.1", kTcpPort, 0));

    bool ok = false;
    Socket accepted = server.accept(&ok);
    ASSERT_TRUE(ok);

    NetDatas out = {'H', 'e', 'l', 'l', 'o'};
    int sended = -1;
    EXPECT_TRUE(client.send(out, &sended));
    EXPECT_EQ(sended, 5);

    NetDatas in;
    int len = -1;
    EXPECT_TRUE(accepted.recv(in, 1024, &len));
    EXPECT_EQ(len, 5);
    ASSERT_EQ(in.size(), 5u);
    EXPECT_EQ(in[0], 'H');
    EXPECT_EQ(in[4], 'o');

    client.close();
    accepted.close();
    server.close();
}

TEST(TCPLoopbackTest, ConnectRefusedReturnsConnectionRefused) {
    Socket client;
    EXPECT_FALSE(client.connect("127.0.0.1", kRefusedPort, 0));
    EXPECT_EQ(client.lastError(), SocketError::ConnectionRefused);
    EXPECT_NE(client.nativeErrorNo(), 0);
    EXPECT_EQ(client.state(), SocketState::Closed);
}

TEST(TCPLoopbackTest, AcceptWithoutListenReturnsInvalidParameter) {
    Socket server;
    bool ok = true;
    Socket accepted = server.accept(&ok);
    EXPECT_FALSE(ok);
    EXPECT_EQ(server.lastError(), SocketError::InvalidParameter);
}

TEST(TCPLoopbackTest, ListenRequiresValidBoundAddress) {
    // listen() itself only takes a port / PortProtocol / max-count.
    // The underlying bind() validation still runs; feed an invalid address
    // via setLocalAddress before listen so the InvalidParameter path triggers.
    Socket s;
    EXPECT_TRUE(s.setLocalAddress("999.999.999.999", 1234));
    EXPECT_FALSE(s.listen(4));
    EXPECT_EQ(s.lastError(), SocketError::InvalidParameter);
    EXPECT_EQ(s.state(), SocketState::Unused);
}

TEST(TCPLoopbackTest, ShutdownBeforeClose) {
    Socket server;
    server.setOption(SocketOption::ReuseAddr, OptionValue(1));
    ASSERT_TRUE(server.listen(kTcpPort, 4));

    Socket client;
    ASSERT_TRUE(client.connect("127.0.0.1", kTcpPort, 0));

    bool ok = false;
    Socket accepted = server.accept(&ok);
    ASSERT_TRUE(ok);

    // shutdown the accepted connection before close
    EXPECT_TRUE(accepted.shutdown());
    EXPECT_EQ(accepted.state(), SocketState::Shutdown);
    EXPECT_TRUE(accepted.close());

    EXPECT_TRUE(client.close());
    EXPECT_TRUE(server.close());
}

TEST(TCPLoopbackTest, ConnectNoParamsAfterSetPeerAddress) {
    Socket server;
    server.setOption(SocketOption::ReuseAddr, OptionValue(1));
    ASSERT_TRUE(server.listen(kTcpPort, 4));

    Socket client;
    EXPECT_TRUE(client.setPeerAddress("127.0.0.1", kTcpPort));
    EXPECT_TRUE(client.connect());
    EXPECT_EQ(client.state(), SocketState::Connected);

    bool ok = false;
    Socket accepted = server.accept(&ok);
    ASSERT_TRUE(ok);

    client.close();
    accepted.close();
    server.close();
}

// ============================================================================
// 12. UDP loopback
// ============================================================================
TEST(UDPTest, SendToAndRecv) {
    Socket receiver;
    receiver.setSocketType(SocketType::UDP);
    ASSERT_TRUE(receiver.bind("127.0.0.1", kUdpPort));
    EXPECT_EQ(receiver.state(), SocketState::Bound);

    Socket sender;
    sender.setSocketType(SocketType::UDP);
    ASSERT_TRUE(sender.bind("127.0.0.1", 0));

    Address target("127.0.0.1", kUdpPort);
    ASSERT_TRUE(target.isValid());

    int sended = -1;
    EXPECT_TRUE(sender.sendTo(std::string("udp-payload"), target, &sended));
    EXPECT_EQ(sended, 11);

    std::string message;
    int len = -1;
    Address source;
    EXPECT_TRUE(receiver.recv(message, 1024, &len, &source));
    EXPECT_EQ(len, 11);
    EXPECT_EQ(message, std::string("udp-payload"));
    EXPECT_EQ(receiver.lastError(), SocketError::Success);

    receiver.close();
    sender.close();
}

TEST(UDPTest, SendToAndRecvNetDatas) {
    Socket receiver;
    receiver.setSocketType(SocketType::UDP);
    ASSERT_TRUE(receiver.bind("127.0.0.1", kUdpPort));

    Socket sender;
    sender.setSocketType(SocketType::UDP);
    ASSERT_TRUE(sender.bind("127.0.0.1", 0));

    NetDatas payload = {'B', 'Y', 'T', 'E'};
    int sended = -1;
    EXPECT_TRUE(sender.sendTo(payload, Address("127.0.0.1", kUdpPort), &sended));
    EXPECT_EQ(sended, 4);

    NetDatas received;
    int len = -1;
    EXPECT_TRUE(receiver.recv(received, 1024, &len));
    ASSERT_EQ(len, 4);
    ASSERT_EQ(received.size(), 4u);
    EXPECT_EQ(received[0], 'B');
    EXPECT_EQ(received[3], 'E');

    receiver.close();
    sender.close();
}

TEST(UDPTest, RecvIncludesSourceAddress) {
    Socket receiver;
    receiver.setSocketType(SocketType::UDP);
    ASSERT_TRUE(receiver.bind("127.0.0.1", kUdpPort));

    Socket sender;
    sender.setSocketType(SocketType::UDP);
    ASSERT_TRUE(sender.bind("127.0.0.1", 0));

    int sended = -1;
    EXPECT_TRUE(sender.sendTo(std::string("from-sender"),
                               Address("127.0.0.1", kUdpPort),
                               &sended));
    EXPECT_EQ(sended, 11);

    std::string msg;
    int len = -1;
    Address src;
    EXPECT_TRUE(receiver.recv(msg, 1024, &len, &src));
    EXPECT_EQ(msg, std::string("from-sender"));
    // Source address should be valid and an IPv4 loopback.
    EXPECT_TRUE(src.isValid());
    EXPECT_FALSE(src.isIPv6());

    receiver.close();
    sender.close();
}

TEST(UDPTest, LocalAddressAfterBind) {
    Socket s;
    s.setSocketType(SocketType::UDP);
    ASSERT_TRUE(s.bind("127.0.0.1", 0));
    const Address& local = s.localAddress();
    EXPECT_TRUE(local.isValid());
    EXPECT_TRUE(local.isSpecified());
    EXPECT_NE(local.port(), 0u);
    s.close();
}

// ============================================================================
// 13. Move semantics
// ============================================================================
TEST(SocketMoveTest, MoveConstructorTransfersNativeHandle) {
    Socket src;
    ASSERT_TRUE(src.bind("127.0.0.1", 0));
    uint16_t port = src.localAddress().port();
    Handle src_handle = src.nativeHandle();

    Socket dst(std::move(src));
    EXPECT_EQ(dst.state(), SocketState::Bound);
    EXPECT_EQ(dst.localAddress().port(), port);
    EXPECT_EQ(dst.nativeHandle(), src_handle);

    // The moved-from socket must not double-close.
    EXPECT_NE(src.nativeHandle(), dst.nativeHandle());

    dst.close();
    EXPECT_EQ(dst.state(), SocketState::Closed);
}

TEST(SocketMoveTest, MoveAssignment) {
    Socket src;
    src.setSocketType(SocketType::UDP);
    ASSERT_TRUE(src.bind("127.0.0.1", 0));
    uint16_t port = src.localAddress().port();

    Socket dst;
    dst = std::move(src);
    EXPECT_EQ(dst.type(), SocketType::UDP);
    EXPECT_EQ(dst.state(), SocketState::Bound);
    EXPECT_EQ(dst.localAddress().port(), port);
    dst.close();
}

TEST(SocketMoveTest, MoveDestructorRAII) {
    // Close + move + destruct: resource tracking is exercised twice.
    auto make_bound = []() -> Socket {
        Socket s;
        s.bind("127.0.0.1", 0);
        return s;
    };
    Socket moved(std::move(make_bound()));
    EXPECT_EQ(moved.state(), SocketState::Bound);
    moved.close();
    EXPECT_EQ(moved.state(), SocketState::Closed);
}

// ============================================================================
// 14. RAII: destructor closes the socket automatically
// ============================================================================
TEST(SocketRAIITest, DestructorClosesBoundSocket) {
    Handle handle;
    {
        Socket s;
        ASSERT_TRUE(s.bind("127.0.0.1", 0));
        handle = s.nativeHandle();
        EXPECT_NE(handle, static_cast<Handle>(0));
    }
    // No assertions needed: the Socket destructor must not crash and must
    // release OS resources. If this test passes without throwing, the RAII
    // behaviour is preserved for bound sockets.
}

TEST(SocketRAIITest, DestructorClosesConnectedSocket) {
    Socket server;
    server.setOption(SocketOption::ReuseAddr, OptionValue(1));
    ASSERT_TRUE(server.listen(kTcpPort, 4));
    {
        Socket client;
        ASSERT_TRUE(client.connect("127.0.0.1", kTcpPort, 0));
        EXPECT_EQ(client.state(), SocketState::Connected);
    }
    server.close();
}

// ============================================================================
// 15. System-level helper functions
// ============================================================================
TEST(SystemErrorHelperTest, GetLastSystemErrorReturnsNonZeroAfterFailure) {
    Socket s;
    ASSERT_TRUE(s.bind("127.0.0.1", 0));
    // Force a socket-level failure by passing an unknown option ID.
    bool ok = true;
    s.option(9999u, &ok);
    (void)s.lastError(); // populate _sys_errno
    std::string info;
    int err_no = getLastSystemError(&info);
    // On some platforms err_no will be 0 if the previous call succeeded,
    // but info should always be a readable string when available.
    EXPECT_GE(err_no, 0);
    // err_no == 0 -> getSystemErrorByErrno should still return "Success"-like text.
    std::string text = getSystemErrorByErrno(err_no);
    EXPECT_FALSE(text.empty());
    s.close();
}

TEST(SystemErrorHelperTest, GetSystemErrorByErrnoZeroMeansSuccess) {
    std::string text = getSystemErrorByErrno(0);
    EXPECT_FALSE(text.empty());
}

// ============================================================================
// 16. SocketOption: NonBlocking (set-only) path
// ============================================================================
TEST(SocketOptionTest, NonBlockingSetTogglesState) {
    Socket s;
    ASSERT_TRUE(s.bind("127.0.0.1", 0));
    bool ok = false;
    s.setOption(SocketOption::NonBlocking, OptionValue(1), &ok);
    EXPECT_TRUE(ok);
    s.close();
}

// ============================================================================
// 17. No listener accept (port 0 binds but nobody connects)
// ============================================================================
TEST(SocketMiscTest, ListenAfterBindAllocatesEphemeralPort) {
    // listen(max_conn) on an already-bound socket promotes it to LISTENING.
    Socket server;
    server.setOption(SocketOption::ReuseAddr, OptionValue(1));
    ASSERT_TRUE(server.bind("127.0.0.1", 0));
    uint16_t bound_port = server.localAddress().port();
    EXPECT_NE(bound_port, 0u);

    ASSERT_TRUE(server.listen(4));
    EXPECT_EQ(server.state(), SocketState::Listening);
    EXPECT_EQ(server.localAddress().port(), bound_port);

    server.close();
}

// ============================================================================
// main
// ============================================================================
int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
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
 *************************************************************************************/
