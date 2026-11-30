#ifndef _EDITOR_WIDGETS_FILEPANELS_SCRIPTPANEL_H
#define _EDITOR_WIDGETS_FILEPANELS_SCRIPTPANEL_H

#include <memory>

#include "edui/textEdit.hpp"
#include "widgets/filePanels/filePanel.hpp"
namespace editor {
class ScriptPanel : public FilePanel {
public:
	ScriptPanel();
	void init() override;
	void refresh() override;
	void saveFile() override;

private:
	std::shared_ptr<edui::TextEdit> textEdit;
};
}  // namespace editor

#endif
