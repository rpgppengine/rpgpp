local ws       = require 'workspace'
local vm       = require 'vm'
local guide    = require 'parser.guide'

local getDesc  = require 'core.hover.description'
local getLabel = require 'core.hover.label'
local jsonb    = require 'json-beautify'
local util     = require 'utility'
local markdown = require 'provider.markdown'
local fs       = require 'bee.filesystem'
local furi     = require 'file-uri'

function export.serializeAndExport(docs, outputDir)
	local jsonPath = outputDir .. '/doc.json'

	--export to json
    local old_jsonb_supportSparseArray = jsonb.supportSparseArray
    jsonb.supportSparseArray = true
    local jsonOk, jsonErr = util.saveFile(jsonPath, jsonb.beautify(docs))
    jsonb.supportSparseArray = old_jsonb_supportSparseArray

    --export to markdown
    local classNames = {}
    local apiIndexMd = markdown()
	apiIndexMd:add('md', '# Lua API Documentation')
	apiIndexMd:emptyLine()

    local mdOk, mdErr
    for _, class in ipairs(docs) do
		local md  = markdown()

		local pass = (string.find(class.name, '.', 1, true) == nil) and (class.name ~= 'LuaLS')

		if pass then
			local classPath = fs.path(outputDir) / (class.name .. ".md")

			if not classNames[class.name] then
				apiIndexMd:add('md', '## [' .. class.name .. '](' .. class.name .. '.md)')
			end

			md:add('md', '# ' .. class.name)
	        md:emptyLine()
	        md:add('md', class.desc)
	        md:emptyLine()
	        if class.defines then
	            for _, define in ipairs(class.defines) do
	                if define.extends then
	                    md:add('lua', define.extends.view)
	                    md:emptyLine()
	                end
	            end
	        end
	        if class.fields then
	            local mark = {}
	            for _, field in ipairs(class.fields) do
	                if not mark[field.name] then
	                    mark[field.name] = true
	                    md:add('md', '## ' .. field.name)
	                    md:emptyLine()
	                    md:add('lua', field.extends.view)
	                    md:emptyLine()
	                    md:add('md', field.desc)
	                    md:emptyLine()
	                end
	            end
	        end
	        md:splitLine()

			classNames[class.name] = true

	        mdOk, mdErr = util.saveFile(classPath:string(), md:string())
	        if not mdOk then
	        	break
	        end
		end
    end

    local indexPath = fs.path(outputDir) / ("index.md")
    util.saveFile(indexPath:string(), apiIndexMd:string())

    --error checking save file
    if (not (jsonOk and mdOk)) then
        return false, {jsonPath, outputDir}, {jsonErr, mdErr}
    end

    return true, {jsonPath, outputDir}
end
