#ifndef _EDITOR_WIDGETS_WINDOWS_ATLASRECTDIALOG_H
#define _EDITOR_WIDGETS_WINDOWS_ATLASRECTDIALOG_H

#include <memory>

#include "edui/confirmDialog.hpp"
#include "edui/signal.hpp"
#include "widgets/worldView/atlasRectDialogCanvas.hpp"
namespace editor {
struct AtlasRectDialog : public edui::ConfirmDialog {
	edui::SignalT<Rectangle> onConfirmed;

	AtlasRectDialog();
	void init(Texture texture, Rectangle atlasRect);

private:
	std::shared_ptr<AtlasRectDialogCanvas> canvas;
};
}  // namespace editor

#endif
