#ifndef _EDITOR_WIDGETS_FILEPANELS_SCRIPTPANEL_H
#define _EDITOR_WIDGETS_FILEPANELS_SCRIPTPANEL_H

#include <memory>

#include "edui/codeEdit.hpp"
#include "edui/label.hpp"
#include "edui/textEdit.hpp"
#include "widgets/filePanels/filePanel.hpp"
#include "widgets/windows/textFindWindow.hpp"
namespace editor {
class ScriptPanel : public FilePanel {
public:
	ScriptPanel();
	void update() override;

	void init() override;
	void refresh() override;
	void saveFile() override;
	void onClose() override;

private:
	std::shared_ptr<edui::CodeEdit> textEdit;
	std::shared_ptr<edui::Label> statusBar;
	std::shared_ptr<TextFindWindow> window;

	bool requestEnable = true;
	void openWindow();
	void onTextEdit(edui::TextEditQuery query);
	std::string processHoverContent(const std::string &content);
};
}  // namespace editor

#endif
