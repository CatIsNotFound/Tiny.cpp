add_rules("mode.debug", "mode.release")
set_project("Tiny.cpp")
set_version("0.4.0")

set_languages("c++11")

-- ============================================================
-- Build options
-- ============================================================
option("build_test")
    set_default(true)
    set_showmenu(true)
    set_description("Build test module")
option_end()

option("build_demo")
    set_default(true)
    set_showmenu(true)
    set_description("Build demo module")
option_end()

option("include_docs")
    set_default(true)
    set_showmenu(true)
    set_description("Include docs directory when installing library")
option_end()

option("use_gpm")
    set_default(false)
    set_showmenu(true)
    set_description("Include gpm library for project (Only for linux).")
option_end()

-- Per-module build switches (mirror CMakeLists.txt options).
-- When `build_all` is ON all modules are built; otherwise only the
-- individually enabled ones are built.
option("build_all")
    set_default(true)
    set_showmenu(true)
    set_description("Build all modules")
option_end()

option("build_dt")
    set_default(false)
    set_showmenu(true)
    set_description("Build DateTime module")
option_end()

option("build_ev")
    set_default(false)
    set_showmenu(true)
    set_description("Build Events module")
option_end()

option("build_net")
    set_default(false)
    set_showmenu(true)
    set_description("Build Net module")
option_end()

option("build_os")
    set_default(false)
    set_showmenu(true)
    set_description("Build OS module")
option_end()

option("build_ini")
    set_default(false)
    set_showmenu(true)
    set_description("Build Ini Parser module")
option_end()

option("build_cmd")
    set_default(false)
    set_showmenu(true)
    set_description("Build Command Parser module")
option_end()

option("build_tui")
    set_default(false)
    set_showmenu(true)
    set_description("Build TUI module")
option_end()

-- ============================================================
-- Module helper
-- ============================================================
-- Add a module target only if it is requested (build_all or its own switch).
-- When build_all is ON every module is a default build; when OFF, only the
-- individually enabled module(s) become the default build target.
local function add_module_target(name, enabled, files)
    if not (has_config("build_all") or enabled) then
        return
    end
    target(name)
        set_kind("static")
        add_files(files)
        set_default(has_config("build_all") or enabled)
    target_end()
end

-- ============================================================
-- Library targets (split per module, mirroring CMakeLists.txt)
-- ============================================================
add_module_target("DateTime", has_config("build_dt"), {
    "src/DateTime/DateTime.cpp",
})

add_module_target("Events", has_config("build_ev"), {
    "src/Events/Events.cpp",
})

add_module_target("Net", has_config("build_net"), {
    "src/Net/Socket.cpp",
})

add_module_target("OS", has_config("build_os"), {
    "src/OS/File.cpp",
    "src/OS/System.cpp",
})

add_module_target("CMD", has_config("build_cmd"), {
    "src/Parser/CommandParser.cpp",
})

add_module_target("INI", has_config("build_ini"), {
    "src/Parser/IniParser.cpp",
})

-- TUI module has platform-specific sources and optional GPM support.
local tui_sources = {
    "src/TUI/Terminal.cpp",
    "src/TUI/Renderer.cpp",
}
if is_plat("windows") then
    table.insert(tui_sources, "src/TUI/win/wcwidth.c")
end

if has_config("build_all") or has_config("build_tui") then
    target("TUI")
        set_kind("static")
        add_files(tui_sources)
        set_default(has_config("build_all") or has_config("build_tui"))

        if has_config("use_gpm") then
            if not is_plat("linux") then
                raise("You are not using Linux, please disable `use_gpm` config.")
            end
            import("lib.detect.find_library")
            local gpm_lib = find_library("libgpm")
            if gpm_lib then
                add_links("libgpm")
                add_defines("TINY_CPP_USE_GPM=1")
            else
                print("-- WARNING: You have not installed libgpm! It will be ignored!")
            end
        end
    target_end()
end

-- Aggregate target: links every built module (mirrors CMake `Tiny`).
if has_config("build_all") then
    target("Tiny")
        set_kind("static")
        add_files("src/Tiny.cpp")

        -- Per-module system libraries, matching CMakeLists.txt linkage.
        if is_plat("windows") then
            add_links("pdh", "advapi32", "ws2_32")
        else
            add_links("pthread")
        end

        add_deps("DateTime", "Events", "Net", "OS", "INI", "CMD", "TUI")

        add_headerfiles("src/(**.hpp)", {
            prefixdir = "Tiny",
            install   = true,
            public    = true,
        })

        if has_config("include_docs") then
            add_installfiles("$(projectdir)/docs/(**.md)", {
                prefixdir = "share/Tiny/docs",
            })
            add_installfiles("$(projectdir)/README*.md", {
                prefixdir = "share/Tiny",
            })
            add_installfiles("$(projectdir)/LICENSE", {
                prefixdir = "share/Tiny",
            })
        end

        if has_config("build_test") then
            add_installfiles("$(projectdir)/test/assets/(**)", {
                prefixdir = "bin/assets",
            })
        end
    target_end()
end

-- ============================================================
-- Test targets
-- ============================================================
if has_config("build_test") and has_config("build_all") then
    add_requires("gtest 1.12.1")

    for _, name in ipairs(os.files("test/Test*.cpp|Test_*.cpp")) do
        local file = path.basename(name)
        target(file)
            set_kind("binary")
            add_packages("gtest")
            add_includedirs("src")
            add_deps("Tiny")
            set_default(true)
            add_files(name)
            add_tests(file)
        target_end()
    end
end

-- ============================================================
-- Demo targets
-- ============================================================
if has_config("build_demo") and has_config("build_all") then
    for _, name in ipairs(os.files("demos/**.cpp")) do
        local file = path.basename(name)
        local dir = path.directory(name)
        local dir_name = path.basename(dir)
        target(dir_name)
            set_kind("binary")
            set_default(true)
            add_includedirs("src")
            add_deps("Tiny")
            add_files(name)
            add_tests(dir_name)
        target_end()
    end
end

-- ============================================================
-- Package definition (xmake repo)
-- ============================================================
package("Tiny.cpp")
    set_homepage("https://github.com/CatIsNotFound/Tiny.cpp/")
    set_description("An extremely small, lightweight, and easy-to-use foundational library.")
    set_license("MIT")
    set_urls("https://github.com/CatIsNotFound/Tiny.cpp.git")

    add_configs("build_test", {description = "Build test module", default = false, type = "boolean"})
    add_configs("build_demo", {description = "Build demo module", default = false, type = "boolean"})
    add_configs("include_docs", {description = "Install docs", default = false, type = "boolean"})
    add_configs("use_gpm", {description = "Enable libgpm (Linux only) ", default = false, type = "boolean"})

    on_load(function (package)
        if package:is_plat("windows") then
            package:add("syslinks", "pdh", "advapi32", "ws2_32", "user32", "shell32")
        else
            package:add("syslinks")
        end

        if package:config("use_gpm") and package:is_plat("linux") then
            package:add("gpm")
        end
    end)

    on_install(function (package)
        import("package.tools.xmake").install(package, {
            configs = {
                build_test   = package:config("build_test"),
                build_demo   = package:config("build_demo"),
                include_docs = package:config("include_docs"),
                use_gpm      = package:config("use_gpm"),
            }
        })
    end)
package_end()
