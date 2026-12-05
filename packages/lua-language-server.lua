package("lua-language-server")
	set_kind("binary")

	set_homepage("https://luals.github.io/wiki/")
	set_description("A language server that offers Lua language support - programmed in Lua")
	set_license("mit")

	if is_plat("windows", "mingw") then
        if is_arch("x86_64", "x64") then
            add_urls("https://github.com/LuaLS/lua-language-server/releases/download/$(version)/lua-language-server-$(version)-win32-x64.zip")
        elseif is_arch("i386", "x86") then
            add_urls("https://github.com/LuaLS/lua-language-server/releases/download/$(version)/lua-language-server-$(version)-win32-ia32.zip")
        end
    elseif is_plat("macosx") then
        if is_arch("arm64", "aarch64") then
            add_urls("https://github.com/LuaLS/lua-language-server/releases/download/$(version)/lua-language-server-$(version)-darwin-arm64.tar.gz")
        else
            add_urls("https://github.com/LuaLS/lua-language-server/releases/download/$(version)/lua-language-server-$(version)-darwin-x64.tar.gz")
        end
    else
        if is_arch("arm64", "aarch64") then
            add_urls("https://github.com/LuaLS/lua-language-server/releases/download/$(version)/lua-language-server-$(version)-linux-arm64.tar.gz")
        else
            add_urls("https://github.com/LuaLS/lua-language-server/releases/download/$(version)/lua-language-server-$(version)-linux-x64.tar.gz")
        end
    end

	add_versions("3.19.2", "93ad326b10f6c00911dd8c450fa098332dbd8f9f45d1052f5636a2d54479b947")

	on_install(function (package)
        os.cp("*", package:installdir())
    end)

    on_test(function (package)
        local exe = path.join(package:installdir("bin"), is_host("windows") and "lua-language-server.exe" or "lua-language-server")
        assert(os.isfile(exe) or os.isfile(path.join(package:installdir(), "bin", "lua-language-server")))
    end)

    on_load(function (package)
		print("$(curdir)")
		print(package:installdir())
		os.cp(package:installdir(), path.join("$(curdir)", "luals"), { copy_if_different = true })
    end)
package_end()
