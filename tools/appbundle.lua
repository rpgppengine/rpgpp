function makeAppBundle(arch, mode)
	local resourcesDirOrigin = path.join(os.curdir(), "resources")

	os.mkdir("RPGPP.app")
	os.mkdir(path.join("RPGPP.app", "Contents"))
	os.mkdir(path.join("RPGPP.app", "Contents", "MacOS"))

	local builddir = format( "./build/macosx/%s/%s/", arch, mode)
	os.cp(builddir, path.join("RPGPP.app", "Contents"))
	os.mv(path.join("RPGPP.app", "Contents", mode), path.join("RPGPP.app", "Contents", "Resources"))
	os.mv(path.join("RPGPP.app", "Contents", "Resources", "editor"), path.join("RPGPP.app", "Contents", "MacOS"))

	os.cp(path.join(resourcesDirOrigin, "icon.icns"), path.join("RPGPP.app", "Contents", "Resources"))
	os.cp(path.join(resourcesDirOrigin, "Info.plist"), path.join("RPGPP.app", "Contents"))
end
