package("lua-language-server")
	set_kind("binary")

	set_homepage("https://luals.github.io/wiki/")
	set_description("A language server that offers Lua language support - programmed in Lua")
	set_license("mit")

	if is_plat("windows", "mingw") then
        if is_arch("x86_64", "x64") then
            add_urls("https://github.com/LuaLS/lua-language-server/releases/download/$(version)/lua-language-server-$(version)-win32-x64.zip")
            add_versions("3.19.2", "4a3dc851b3b31e7b75a23f645d1ba4a2137579a55f5fa4edbb17a3e2a6254044")
        elseif is_arch("i386", "x86") then
            add_urls("https://github.com/LuaLS/lua-language-server/releases/download/$(version)/lua-language-server-$(version)-win32-ia32.zip")
            add_versions("3.19.2", "0f6a771fdfba39cdfa9953c0cec1d920f05ee1b9f248392d27524a135e22737a")
        end
    elseif is_plat("macosx") then
        if is_arch("arm64", "aarch64") then
            add_urls("https://github.com/LuaLS/lua-language-server/releases/download/$(version)/lua-language-server-$(version)-darwin-arm64.tar.gz")
            add_versions("3.19.2", "79149584320a23bd5fcd5bc31f47a1975acd8a4560a0e89036bb1016fa61687f")
        else
            add_urls("https://github.com/LuaLS/lua-language-server/releases/download/$(version)/lua-language-server-$(version)-darwin-x64.tar.gz")
            add_versions("3.19.2", "6f2174ece5ec63bcd9d5b22b2c902445c1cd9045fafe48c62602448ebf4c09cc")
        end
    else
        if is_arch("arm64", "aarch64") then
            add_urls("https://github.com/LuaLS/lua-language-server/releases/download/$(version)/lua-language-server-$(version)-linux-arm64.tar.gz")
            add_versions("3.19.2", "17b8e401a874440adeb649e5024c364f2bb9d15156c74a40e56d1ae9a1b2e4f2")
        else
            add_urls("https://github.com/LuaLS/lua-language-server/releases/download/$(version)/lua-language-server-$(version)-linux-x64.tar.gz")
            add_versions("3.19.2", "93ad326b10f6c00911dd8c450fa098332dbd8f9f45d1052f5636a2d54479b947")
        end
    end

	on_install(function (package)
		local source = path.join(os.projectdir(), "tools", "init.lua")
		local dest = path.join(package:installdir(), "script", "cli", "doc", "init.lua")

		print(source)

        os.cp("*", package:installdir())
        os.cp(source, dest)
    end)

    on_test(function (package)
        local exe = path.join(package:installdir("bin"), is_host("windows") and "lua-language-server.exe" or "lua-language-server")
        assert(os.isfile(exe) or os.isfile(path.join(package:installdir(), "bin", "lua-language-server")))
    end)

    on_load(function (package)
		os.cp(package:installdir(), path.join("$(curdir)", "luals"), { copy_if_different = true })
    end)
package_end()
