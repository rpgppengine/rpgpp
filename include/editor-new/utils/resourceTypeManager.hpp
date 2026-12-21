#ifndef _EDITOR_UTILS_RESOURCETYPEMANAGER_H
#define _EDITOR_UTILS_RESOURCETYPEMANAGER_H

#include <cstddef>
#include <filesystem>
#include <fstream>
#include <functional>
#include <map>
#include <memory>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "cereal/archives/json.hpp"
#include "cereal/archives/portable_binary.hpp"
#include "cereal/details/helpers.hpp"
#include "edui/container.hpp"
#include "edui/fileChooser.hpp"
#include "raylib.h"
#include "resource.hpp"
#include "widgets/filePanels/filePanel.hpp"

namespace editor {
struct ResourceIoResult {
	bool success = false;
	std::string message;
};

struct ResourceFactory {
	RPGPP_RESOURCE typeId;
	bool textFileMode = false;
	std::function<std::unique_ptr<Resource>(std::string)> instantiate;
	std::function<ResourceIoResult(std::filesystem::path, std::unique_ptr<Resource> &)> load;
	std::function<void(std::filesystem::path, std::unique_ptr<Resource> &)> save;
	std::function<std::string(std::filesystem::path)> saveBin;
	std::function<std::shared_ptr<FilePanel>()> createPanel;
};

class ResourceTypeManager {
public:
	ResourceTypeManager();
	const std::vector<edui::FileCategory> &getCategories();
	const edui::FileCategory &getCategory(const std::string &title);
	int getIconByExtension(const std::string &ext);
	const edui::FileCategory &getCategoryBYExtension(const std::string &ext);
	bool getTypeTitleByExtension(const std::string &ext, std::string *title);
	size_t totalResourceCount(const std::filesystem::path &base);

	template <typename T, typename TPanel>
	void addT(const std::string &title, RPGPP_RESOURCE typeId, bool asTextFile = false) {
		if (std::is_base_of_v<Resource, T> && std::is_base_of_v<FilePanel, TPanel>) {
			ResourceFactory data;
			data.typeId = typeId;
			data.textFileMode = asTextFile;
			data.instantiate = [](std::string) {
				std::unique_ptr<Resource> ptr = std::make_unique<T>();
				return std::move(ptr);
			};
			data.createPanel = [] {
				std::shared_ptr<FilePanel> ptr = std::make_unique<TPanel>();
				return ptr;
			};

			if (!asTextFile) {
				data.load = [](std::filesystem::path fpath, std::unique_ptr<Resource> &out) {
					ResourceIoResult res;
					res.success = true;

					std::ifstream stream(fpath);

					out = std::make_unique<T>();
					T &resource = out->as<T>();
					try {
						cereal::JSONInputArchive ar(stream);
						ar(resource);
					} catch (cereal::Exception &e) {
						res.success = false;
						res.message = e.what();
					}

					return res;
				};
				data.save = [](std::filesystem::path fpath, std::unique_ptr<Resource> &ptr) {
					std::ofstream stream(fpath);

					ptr->beforeSave();
					T &res = ptr->as<T>();
					cereal::JSONOutputArchive ar(stream);
					ar(res);
				};
				data.saveBin = [](std::filesystem::path fpath) {
					std::shared_ptr<Resource> resource = std::make_shared<T>();
					resource->beforeSave();
					T &res = resource->as<T>();

					bool valid = false;
					std::stringstream str;
					std::string final = "";

					try {
						std::ifstream stream(fpath);
						cereal::JSONInputArchive ar(stream);
						ar(res);
						valid = true;
					} catch (cereal::Exception ex) {
						valid = false;
						final = "";
						TraceLog(TraceLogLevel::LOG_WARNING,
								 TextFormat("JSON Exception for %s: %s", fpath.string().c_str(), ex.what()));
						return final;
					}

					try {
						cereal::PortableBinaryOutputArchive binAr(str);
						binAr(res);
						final = str.str();
						valid = true;
					} catch (cereal::Exception ex) {
						valid = false;
						final = "";
						TraceLog(TraceLogLevel::LOG_WARNING,
								 TextFormat("JSON Exception for %s: %s", fpath.string().c_str(), ex.what()));
					}

					return final;
				};
			} else {
				data.load = [](std::filesystem::path fpath, std::unique_ptr<Resource> &out) {
					out = std::make_unique<T>();
					return ResourceIoResult{true, ""};
				};
				data.save = [](std::filesystem::path fpath, std::unique_ptr<Resource> &ptr) {
					SaveFileText(fpath.string().c_str(), "--write your text here");
				};
			}

			factories[title] = data;
		}
	}

	bool hasFactory(const std::string &title);
	ResourceFactory &getFactory(const std::string &title);
	RPGPP_RESOURCE getEnum(const std::string &title);
	std::string getTitle(RPGPP_RESOURCE resId);
	std::vector<std::filesystem::path> findAllOfType(const std::filesystem::path &base, const std::string &title);

private:
	std::vector<edui::FileCategory> types = {};
	std::map<std::string, ResourceFactory> factories = {};
	void addCategory(const std::string &title, std::vector<std::string> extensions, int iconId = ICON_FILE);
	void addDefaults();
};
}  // namespace editor

#endif
