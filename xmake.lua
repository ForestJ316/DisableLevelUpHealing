-- set minimum xmake version
set_xmakever("3.0.0")

-- enable REX::INI before pulling in CommonLibF4
set_config("commonlib_ini", true)

-- includes
includes("extern/commonlibf4")

-- set project
set_project("DisableLevelUpHealing")
set_version("1.0.3")
set_license("GPL-3.0")

-- set defaults
set_languages("c++23")
set_warnings("allextra")

-- set policies
set_policy("package.requires_lock", true)

-- add rules
add_rules("mode.debug", "mode.releasedbg")
add_rules("plugin.vsxmake.autoupdate")

-- targets
target("DisableLevelUpHealing", function()
    set_kind("shared")
    set_arch("x64")

    -- add dependencies to target
    add_deps("commonlibf4")
	-- match CommonLibF4's runtime slot count (its xmake define is not public, so REL::ID would silently truncate to 1 slot)
    add_defines("COMMONLIB_RUNTIMECOUNT=3")

    before_build(function (target)
        local major, minor, patch = (target:version() or ""):match("^(%d+)%.(%d+)%.(%d+)$")
        if not major then
            raise("Bad version - expected major.minor.patch, got %s", tostring(target:version()))
        end
        target:add("defines", 
            "versionMajor = " .. major,
            "versionMinor = " .. minor,
            "versionPatch = " .. patch)
    end)

    -- add src files
    add_files("src/**.cpp")
    add_headerfiles("src/**.h")
    add_includedirs("src")
    set_pcxxheader("src/pch.h")

	-- add extra files
	add_extrafiles(".clang-format")
end)
