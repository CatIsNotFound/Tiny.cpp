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

#ifndef TINY_CPP_OS_SYSTEM_HPP
#define TINY_CPP_OS_SYSTEM_HPP
#include <deque>
#include <vector>
#include <functional>
#include <unordered_map>
#include <memory>

#include "File.hpp"


namespace Tiny {
    namespace OS {
#if defined(_WIN32) || defined(_WIN64)
        constexpr const char* Name("windows");
#elif defined(__android__)
        constexpr const char* Name("android");
#elif defined(__APPLE__)
        constexpr const char* Name("apple");
#elif defined(__linux__)
        constexpr const char* Name("linux");
#elif defined(__FreeBSD__)
        constexpr const char* Name("FreeBSD");
#elif defined(__unix__)
        constexpr const char* Name("unix");
#else
        constexpr const char* Name("unknown");
#endif
        struct HostInfo {
            std::string host_name{};
            std::string user_name{};
            std::string os_name{};
            std::string machine{};
            std::string version{};
        };

        enum class CPU_Arch {
            Unknown     = 0,
            X86         = 1,
            X86_64      = 2,
            ARM32       = 3,
            ARM64       = 4,
            LoongArch   = 5,  /* Loong Arch, including LA32R, LA32S, LA64 */
            MIPS        = 6,  /* MIPS, including MIPS32, MIPS64 */
            RISCV       = 7,  /* RISC-V, including riscv32, riscv64 */
            IA64        = 8
        };

        struct CPU {
            std::string name{};
            CPU_Arch machine{};
            uint32_t cores{};
            uint32_t page_size{};
            float total_usage{};
            std::vector<float> usages{};
        };

        struct Memory {
            size_t total_ram{};
            size_t free_ram{};
            size_t available_ram{};
            size_t used_ram{};
            size_t total_swap{};
            size_t free_swap{};
#ifdef __APPLE__
            size_t app_free_mem{};
            size_t app_active_mem{};
            size_t app_inactive_mem{};
            size_t app_wired_mem{};
            size_t app_compress_mem{};
            size_t app_speculative_mem{};
#endif
        };

        struct DiskSpace {
            size_t total_bytes{};
            size_t free_bytes{};
            size_t used_bytes{};
            size_t available_bytes{};
        };

        const char* getCPUArchName(CPU_Arch cpu_arch);
        HostInfo currentHostInfo();
        CPU currentCPUInfo(size_t internal = 50);
        Memory currentMemory();
        DiskSpace currentDiskSpace();
        bool getHostInfo(HostInfo& info);
        bool getCPUInfo(CPU& info, size_t internal = 50);
        bool getMemory(Memory& memory);
        bool getDiskSpace(DiskSpace& disk_space);
        CPU_Arch getCurrentCPUArch();

        uint32_t lastSystemError(std::string* info = nullptr);
        bool isAdmin();

        namespace Process {
            enum class Status {
                Unknown,
                Running,
                Idle,
                Sleeping,
                UninterruptibleSleep,
                Stopped,
                Zombie,
                Terminated
            };
            struct Process {
                /// Process ID
                size_t pid{};
                /// Parent Process ID
                size_t ppid{};
                /// Process name
                std::string name{};
                /// Command line (p.s: In Windows, it will be shown the Execute Path possibly)
                std::string command{};
                /// Process Status
                Status status{};
                /// CPU Usage (%)
                float cpu{};
                /// Memory Usage (bytes)
                size_t memory{};
                /// User name
                std::string user_name{};
                /// Get current error code when capture. (p.s: Only supported on Windows.)
                /// @warning It will be removed possibly, please do not try to use it!
                uint32_t error_code{};

                explicit Process() = default;
                explicit Process(size_t pid, bool get_more = false, size_t delay_ms = 500) : pid(pid) {
                    update(pid, get_more, delay_ms);
                }
                void update(size_t PID, bool get_more = false, size_t delay_ms = 500);
                void update(bool get_more = false, size_t delay_ms = 500);
                void reset();
                static Process currentProcess(bool get_more = false, size_t delay_ms = 500);
            };

            std::vector<Process> listProcess(bool get_more = false, size_t delay_ms = 500, bool *ok = nullptr);
            bool listProcess(std::vector<Process>& list, bool get_more = false, size_t delay_ms = 500,
                             bool remove_terminated_process = true, std::vector<size_t>* remove_pid_list = nullptr);
            bool updateProcessList(std::vector<Process>& list, bool get_more = false, size_t delay_ms = 500,
                                   bool remove_terminated_process = true, std::vector<size_t>* remove_pid_list = nullptr);

            class Child {
            public:
                explicit Child(bool catch_mode = true, bool use_pipe2 = true);
                explicit Child(const std::string& execute_path, bool catch_mode = true, bool use_pipe2 = true);
                ~Child();

                bool run(const std::string &programme);
                bool exec(const std::string& command);

                int wait();
                int stop(size_t timeout_ms = 5000);
                void terminate();
                void kill();

                size_t pid() const;
                bool   running() const;
                int    exitCode() const;
                std::string catchOutput(int64_t timeout_ms = 0, bool* ok = nullptr) const;
                std::string catchError(int64_t timeout_ms = 0, bool* ok = nullptr) const;
                bool catchAll(std::string& output, std::string& error, int64_t timeout_ms = 0) const;
                std::string lastOutput(bool *ok = nullptr) const;
                std::string lastError(bool *ok = nullptr) const;
                std::string output(bool *ok = nullptr) const;
                std::string errorOutput(bool *ok = nullptr) const;
            private:
                class __SUBPROCESS_PIMPL__;
                std::unique_ptr<__SUBPROCESS_PIMPL__> _pimpl;
            };

            int  exec(const std::string& command, size_t timeout_ms = 0,
                  std::string* output = nullptr, std::string* error = nullptr);
            bool detach(const std::string &programme, size_t* pid = nullptr);
            bool kill(size_t pid, bool force = false);
        }

        using SubProcess = Process::Child;

        API_DEPRECATED("Please use `Tiny::OS::Process::exec()` function instead! It will be removed in next version.")
        inline int  exec(const std::string& command, size_t timeout_ms = 0,
                         std::string* output = nullptr, std::string* error = nullptr) {
            return Process::exec(command, timeout_ms, output, error);
        }

        class FileSystem {
        public:
            static bool chDir(const Path& path);
            static bool chDir(const std::string& path);
            static bool mkDir(const Path& path);
            static bool mkDir(const std::string& path);
            static bool mkFile(const Path& path, const std::vector<uint8_t>& data = {});
            static bool mkFile(const std::string& path, const std::vector<uint8_t>& data = {});
            static bool mkFile(const Path& path, const std::string& data);
            static bool mkFile(const std::string& path, const std::string& data);
            static bool mkLink(const std::string& path, const std::string& link_dest);
            static bool mkLink(const std::string& path, const Path& link_dest);
            static bool cpFile(const Path& src, const Path& dest);
            static bool cpFile(const Path& src, const std::string& dest);
            static bool cpDir(const Path& src, const Path& dest);
            static bool cpDir(const Path& src, const std::string& dest);
            static bool mvFile(const Path& src, const Path& dest);
            static bool mvFile(const Path& src, const std::string& dest);
            static bool mvDir(const Path& src, const Path& dest);
            static bool mvDir(const Path& src, const std::string& dest);
            static bool rmFile(const Path& path);
            static bool rmFile(const std::string& path);
            static bool rmDir(const Path& path, bool recursion = false);
            static bool rmDir(const std::string& path, bool recursion = false);
            static Path currentPath();
            static Path homePath();
            static Path cachePath();
            static Path localDataPath();

            static std::vector<Path> listPath(const Path& path, uint8_t recursion_count = 1,
                                              const std::function<bool(const Path&)>& filter = {});
            static std::vector<Path> listPath(const std::string& path, uint8_t recursion_count = 1,
                                              const std::function<bool(const Path&)>& filter = {});
            static std::vector<Path> listPath(uint8_t recursion_count = 1,
                                              const std::function<bool(const Path&)>& filter = {});
            using LayerMap = std::unordered_map<size_t, std::vector<Path>>;
            static LayerMap listPathEx(const Path& path, uint8_t recursion_count = 1,
                                                const std::function<bool(const Path&, bool&)>& found_event = {});
            static LayerMap listPathEx(const std::string& path, uint8_t recursion_count = 1,
                                                const std::function<bool(const Path&, bool&)>& found_event = {});
        private:
            static bool rmDirCompletely(const Path& path);
            static std::deque<std::string> mkDirCompletely(const Path& path);
            static std::vector<Path> listAllPath(const Path &path, uint8_t current_recursion, uint8_t recursion_count,
                                                 const std::function<bool(const Path &)> &filter = {});
            static LayerMap listAllPaths(const Path &path, uint8_t current_recursion, uint8_t recursion_count,
                                         bool &stop_all,
                                         const std::function<bool(const Path&, bool&)>& found_event = {});
        };

        class FileSnapShot {
        public:
            enum Trigger : uint8_t {
                None         = 0,
                Filename     = 1,
                Filesize     = 2,
                Permission   = 4,
                Timestamp    = 8,
                Owner        = 16,
                Metadata     = 31,
                Context      = 32,
                All          = 63
            };

            struct CaptureResult {
                size_t index{};
                uint8_t trigger{};
                CaptureResult() = default;
                CaptureResult(size_t index, uint8_t trigger) : index(index), trigger(trigger) {}
            };

            explicit FileSnapShot() = default;
            FileSnapShot(Trigger trigger) : _trigger(trigger) {}
            ~FileSnapShot() = default;

            void addPath(Path* path);
            void addPath(Path& path);
            void removePath(const std::string& path);
            void removePath(Path* path);
            void removePath(Path& path);
            void clearAll();
            void clearSnapshot();
            void setTrigger(Trigger trigger);

            bool check(uint32_t check_count = 1, uint32_t check_delay_ms = 1000, std::vector<CaptureResult> *result = nullptr);
            uint8_t trigger() const;

            Path& operator[](size_t index) const { return *_last_paths_snapshot[index]; }
            size_t count() const { return _last_paths_snapshot.size(); }
            size_t size() const { return _last_paths_snapshot.size(); }

            FileSnapShot(const FileSnapShot&) = delete;
            FileSnapShot(FileSnapShot&&) = delete;
            FileSnapShot& operator=(const FileSnapShot&) = delete;
            FileSnapShot& operator=(FileSnapShot&&) = delete;
        private:
            void init();
            void compare();
            void endCapture();

            struct CRC32_Cmp {
                uint32_t last_crc32{};
                uint32_t cur_crc32{};
                bool operator==(const CRC32_Cmp &other) const {
                    return last_crc32 == other.last_crc32 && cur_crc32 == other.cur_crc32;
                }
                bool operator!=(const CRC32_Cmp &other) const {
                    return last_crc32 != other.last_crc32 || cur_crc32 != other.cur_crc32;
                }
            };
            struct FMetaData {
                std::string _path{};
                FileType    _type{};
                std::array<::Tiny::OS::Permission, 3> _permission{};
                int64_t _last_access_time{};
                int64_t _last_write_time{};
                int64_t _last_create_time{};
                size_t _file_size{};
                size_t _node_id{};
                std::string owner{}, group{};
            };
            struct Snapshot {
                FMetaData meta_data{};
                bool detect_file{};
                struct Files_CRC32 {
                    CRC32_Cmp before{};
                    CRC32_Cmp after{};
                    bool operator==(const Files_CRC32 &other) const {
                        return before == other.before && after == other.after;
                    }
                    bool operator!=(const Files_CRC32 &other) const {
                        return before != other.before || after != other.after;
                    }
                } files_crc32{};
            };

            struct Result {
                Snapshot before, after;
                uint8_t trigger{};
            };

            Snapshot makeSnapShot(const Path& path);

            uint8_t _trigger{};
            std::vector<Path*> _last_paths_snapshot;
            std::unordered_map<uint64_t, Result> _result_map;
        };
    }
}

#endif //TINY_CPP_OS_SYSTEM_HPP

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
