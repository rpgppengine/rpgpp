#include "widgets/roomLayerPages.hpp"

#include <memory>

#include "room.hpp"
#include "widgets/layerPanels/actorsLayerPanel.hpp"
#include "widgets/layerPanels/collisionsLayerPanel.hpp"
#include "widgets/layerPanels/propsLayerPanel.hpp"
#include "widgets/layerPanels/roomLayerPanel.hpp"
#include "widgets/layerPanels/tilesLayerPanel.hpp"
#include "widgets/roomToolbar.hpp"

using namespace editor;

RoomLayerPages::RoomLayerPages() {
	setPage<TilesLayerPanel>(ROOM_TILES);
	setPage<CollisionsLayerPanel>(ROOM_COLLISIONS);
	setPage<ActorsLayerPanel>(ROOM_ACTORS);
	setPage<PropsLayerPanel>(ROOM_PROPS);

	showPage(ROOM_TILES);
	getPage(ROOM_TILES)->showTool(TOOL_HAND);
}

void RoomLayerPages::init(Room *room) {
	this->room = room;

	for (auto &page : pages) {
		page->room = room;
	}
}

void RoomLayerPages::showPage(RoomLayerId id) {
	if (auto sharedPage = lastPage.lock()) {
		sharedPage->setVisible(false);
	}

	pages[id]->setVisible(true);
	lastPage = pages[id];
}

std::shared_ptr<RoomLayerPanel> RoomLayerPages::getPage(RoomLayerId id) { return pages[id]; }

std::shared_ptr<RoomLayerPanel> RoomLayerPages::getCurrentPage() {
	std::shared_ptr<RoomLayerPanel> res = nullptr;
	if (auto sharedPage = lastPage.lock()) {
		res = sharedPage;
	}
	return res;
}

RoomLayerId RoomLayerPages::getCurrentPageId() {
	RoomLayerId res;
	if (auto sharedPage = lastPage.lock()) {
		res = static_cast<RoomLayerId>(sharedPage->referId - 1);
	}
	return res;
}
