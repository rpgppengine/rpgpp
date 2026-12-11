local function _Load(filepath)
	local res = {}
	res.sections = {}
	res.keys = {}

	for line in io.lines(filepath) do
		if string.sub(line, 1, 1) == '[' then
			local sectionName = string.sub(line, 2, #line - 1)
			table.insert(res.sections, sectionName)
		else
			local findStart, findEnd = string.find(line, '=')
			local key = string.sub(line, 1, findStart - 1)
			local val = string.sub(line, findEnd + 1, #line)
			local item = {
				key = key,
				val = val
			}
			table.insert(res.keys, item)
		end
	end

	return res
end

local function _Compare(base, target, filename)
	local missingSections = {}
	local extraSections = {}

	local missing = {}
	local extra = {}
	local untranslated = {}

	for i,baseSection in ipairs(base.sections) do
		local found = false

		for j,targetSection in ipairs(target.sections) do
			if baseSection == targetSection then
				found = true
			end
		end

		if not found then
			table.insert(missingSections, baseSection)
		end
	end
	for i, targetSection in ipairs(target.sections) do
		local found

		for j,baseSection in ipairs(base.sections) do
			if baseSection == targetSection then
				found = true
			end
		end

		if not found then
			table.insert(extraSections, targetSection)
		end
	end

	for i,baseKey in ipairs(base.keys) do
		local found = false

		for j,targetKey in ipairs(target.keys) do
			if baseKey.key == targetKey.key then
				found = true
			end
		end

		if not found then
			table.insert(missing, baseKey)
		end
	end
	for i,targetKey in ipairs(target.keys) do
		local found = false
		local untranslatedFlag = false

		for j,baseKey in ipairs(base.keys) do
			if baseKey['val'] == targetKey['val'] then
				untranslatedFlag = true
			elseif baseKey['key'] == targetKey['key'] then
				found = true
			end
		end
		if untranslatedFlag then
			table.insert(untranslated, targetKey)
		end
		if not found then
			table.insert(extra, targetKey)
		end
	end

	print(#base.keys)
	print(#missing)

	local translatedCnt = #base.keys - #missing - #untranslated
	local percent = translatedCnt / #base.keys * 100

	print("\n" .. filename .. "\n" .. "--------")
	print("Completion: " .. string.format("%.2f", percent) .. "%")

	if #missingSections == 0 and #missing == 0 and #extraSections == 0 and #extra == 0 and #untranslated == 0 then
		print("Completely translated!")
	else
		if #missingSections > 0 then
			print("\n")
			print("Missing sections:")
			for i,item in ipairs(missingSections) do
				print(item)
			end
		end
		if #missing > 0 then
			print("\n")
			print("Missing keys:")
			for i,item in ipairs(missing) do
				print(item.key)
			end
		end

		if #extraSections > 0 then
			print("\n")
			print("Extra sections:")
			for i,item in ipairs(extraSections) do
				print(item)
			end
		end
		if #extra > 0 then
			print("\n")
			print("Extra keys:")
			for i,item in ipairs(extra) do
				print(item.key)
			end
		end

		if #untranslated > 0 then
			print("\n")
			print("Untanslated keys:")
			for i,item in ipairs(untranslated) do
				print(item.key)
			end
		end
	end
end

function Main()
	local baseDir = "resources/translations/"

	local translatedFiles = os.files(baseDir .. "*.ini")
	local baseFile = baseDir .. "en.ini"

	local base = _Load(baseFile)

	for _, filepath in ipairs(translatedFiles) do
		local pass = path.filename(filepath) ~= 'langs.ini'
		if path.filename(filepath) ~= path.filename(baseFile) and pass then
			local target = _Load(filepath)
			_Compare(base, target, path.filename(filepath))
		end
	end

end
