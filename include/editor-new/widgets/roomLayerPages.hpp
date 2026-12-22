#ifndef _EDITOR_WIDGETS_ROOMLAYERPANELCONTAINER_H
#define _EDITOR_WIDGETS_ROOMLAYERPANELCONTAINER_H

#include <array>
#include <cstddef>
#include <memory>
#include <type_traits>

#include "edui/container.hpp"
#include "edui/signal.hpp"
#include "room.hpp"
#include "roomtypes.hpp"
#include "widgets/layerPanels/roomLayerPanel.hpp"
namespace editor {
const float PAGE_PLACE_ALPHA = 0.5f;

struct RoomLayerPages : public edui::Container {
	edui::SignalT<RoomLayerObjVariant> onSubmit;

	RoomLayerPages();
	void init(Room *room);

	void showPage(RoomLayerId id);
	std::shared_ptr<RoomLayerPanel> getPage(RoomLayerId id);
	std::shared_ptr<RoomLayerPanel> getCurrentPage();
	RoomLayerId getCurrentPageId();

private:
	Room *room = nullptr;
	std::array<std::shared_ptr<RoomLayerPanel>, ROOM_LAYER_COUNT> pages = {};
	std::weak_ptr<RoomLayerPanel> lastPage;

	template <typename T>
	void setPage(size_t id) {
		if (std::is_base_of_v<RoomLayerPanel, T>) {
			std::shared_ptr<RoomLayerPanel> page = std::make_shared<T>();
			page->setSize({1, 0}, {1, 0});
			page->visible = false;
			page->referId = id + 1;
			add(page);
			pages[id] = page;

			std::weak_ptr<RoomLayerPanel> weakPage = page;
			page->onSubmit.connect([this, weakPage](RoomLayerObjVariant var) {
				if (auto sharedPage = weakPage.lock()) {
					if (getCurrentPage()->referId == sharedPage->referId) {
						onSubmit.invoke(var);
					}
				}
			});
		}
	}
};
}  // namespace editor

#endif
