#include "app/EditorWindow.h"
#include "document/Document.h"
#include "theme/ThemeManager.h"
#include "parser/FountainParser.h"
#include "parser/OutlineScene.h"

#include <imgui.h>
#include <nfd.h>

#include <fstream>
#include <sstream>

namespace Beat {

int EditorWindow::s_windowCounter = 0;

EditorWindow::EditorWindow(ThemeManager* themeManager)
    : themeManager_(themeManager)
    , windowId_(++s_windowCounter) {
    setupEditor();
}

EditorWindow::~EditorWindow() = default;

void EditorWindow::setupEditor() {
    setupFountainLanguage();
    
    // Configure editor
    textEditor_.SetShowWhitespaces(false);
    textEditor_.SetTabSize(4);
    
    // Apply theme colors
    if (themeManager_) {
        textEditor_.SetPalette(themeManager_->editorPalette());
    }
}

void EditorWindow::setupFountainLanguage() {
    // Define Fountain syntax highlighting
    static const char* const keywords[] = {
        "INT", "EXT", "EST", "INT./EXT", "I/E",
        "FADE IN:", "FADE OUT.", "FADE TO:", 
        "CUT TO:", "SMASH CUT TO:", "CUT TO BLACK.",
        "DISSOLVE TO:", "FLASH CUT TO:", "FREEZE FRAME:",
        "IRIS IN:", "IRIS OUT:", "MATCH CUT TO:",
        "JUMP CUT TO:", "TIME CUT:", "WIPE TO:",
        nullptr
    };
    
    static const char* const identifiers[] = {
        nullptr
    };
    
    TextEditor::LanguageDefinition lang;
    
    for (auto& k : keywords) {
        if (k) lang.mKeywords.insert(k);
    }
    
    lang.mTokenize = [](const char* inBegin, const char* inEnd, 
                        const char*& outBegin, const char*& outEnd,
                        TextEditor::PaletteIndex& paletteIndex) -> bool {
        paletteIndex = TextEditor::PaletteIndex::Max;
        
        while (inBegin < inEnd && std::isblank(*inBegin)) {
            inBegin++;
        }
        
        if (inBegin >= inEnd) {
            return false;
        }
        
        // Scene headings (INT./EXT./etc.)
        if (inBegin == inEnd || *inBegin == '\n') {
            return false;
        }
        
        // Check for forced elements
        if (*inBegin == '.') {
            // Forced scene heading
            outBegin = inBegin;
            while (inBegin < inEnd && *inBegin != '\n') inBegin++;
            outEnd = inBegin;
            paletteIndex = TextEditor::PaletteIndex::Keyword;
            return true;
        }
        
        if (*inBegin == '@') {
            // Forced character
            outBegin = inBegin;
            while (inBegin < inEnd && *inBegin != '\n') inBegin++;
            outEnd = inBegin;
            paletteIndex = TextEditor::PaletteIndex::KnownIdentifier;
            return true;
        }
        
        if (*inBegin == '>') {
            outBegin = inBegin;
            while (inBegin < inEnd && *inBegin != '\n') inBegin++;
            outEnd = inBegin;
            // Check if centered (><) or transition (>)
            if (outEnd > outBegin && *(outEnd - 1) == '<') {
                paletteIndex = TextEditor::PaletteIndex::String;
            } else {
                paletteIndex = TextEditor::PaletteIndex::Preprocessor;
            }
            return true;
        }
        
        if (*inBegin == '#') {
            // Section
            outBegin = inBegin;
            while (inBegin < inEnd && *inBegin != '\n') inBegin++;
            outEnd = inBegin;
            paletteIndex = TextEditor::PaletteIndex::Preprocessor;
            return true;
        }
        
        if (*inBegin == '=') {
            // Synopsis or page break
            outBegin = inBegin;
            while (inBegin < inEnd && *inBegin != '\n') inBegin++;
            outEnd = inBegin;
            paletteIndex = TextEditor::PaletteIndex::Comment;
            return true;
        }
        
        if (*inBegin == '~') {
            // Lyrics
            outBegin = inBegin;
            while (inBegin < inEnd && *inBegin != '\n') inBegin++;
            outEnd = inBegin;
            paletteIndex = TextEditor::PaletteIndex::CharLiteral;
            return true;
        }
        
        // Notes [[...]]
        if (*inBegin == '[' && inBegin + 1 < inEnd && *(inBegin + 1) == '[') {
            outBegin = inBegin;
            inBegin += 2;
            while (inBegin < inEnd - 1 && !(*inBegin == ']' && *(inBegin + 1) == ']')) {
                inBegin++;
            }
            if (inBegin < inEnd - 1) inBegin += 2;
            outEnd = inBegin;
            paletteIndex = TextEditor::PaletteIndex::Comment;
            return true;
        }
        
        // Omissions /*...*/
        if (*inBegin == '/' && inBegin + 1 < inEnd && *(inBegin + 1) == '*') {
            outBegin = inBegin;
            inBegin += 2;
            while (inBegin < inEnd - 1 && !(*inBegin == '*' && *(inBegin + 1) == '/')) {
                inBegin++;
            }
            if (inBegin < inEnd - 1) inBegin += 2;
            outEnd = inBegin;
            paletteIndex = TextEditor::PaletteIndex::MultiLineComment;
            return true;
        }
        
        // Bold **...**
        if (*inBegin == '*' && inBegin + 1 < inEnd && *(inBegin + 1) == '*') {
            outBegin = inBegin;
            inBegin += 2;
            while (inBegin < inEnd - 1 && !(*inBegin == '*' && *(inBegin + 1) == '*')) {
                if (*inBegin == '\n') break;
                inBegin++;
            }
            if (inBegin < inEnd - 1 && *inBegin == '*') inBegin += 2;
            outEnd = inBegin;
            paletteIndex = TextEditor::PaletteIndex::String;
            return true;
        }
        
        // Italic *...*
        if (*inBegin == '*') {
            outBegin = inBegin;
            inBegin++;
            while (inBegin < inEnd && *inBegin != '*' && *inBegin != '\n') {
                inBegin++;
            }
            if (inBegin < inEnd && *inBegin == '*') inBegin++;
            outEnd = inBegin;
            paletteIndex = TextEditor::PaletteIndex::CharLiteral;
            return true;
        }
        
        // Underline _..._
        if (*inBegin == '_') {
            outBegin = inBegin;
            inBegin++;
            while (inBegin < inEnd && *inBegin != '_' && *inBegin != '\n') {
                inBegin++;
            }
            if (inBegin < inEnd && *inBegin == '_') inBegin++;
            outEnd = inBegin;
            paletteIndex = TextEditor::PaletteIndex::String;
            return true;
        }
        
        // Default - consume word/line
        outBegin = inBegin;
        while (inBegin < inEnd && *inBegin != ' ' && *inBegin != '\t' && 
               *inBegin != '\n' && *inBegin != '*' && *inBegin != '_' &&
               *inBegin != '[' && *inBegin != '/') {
            inBegin++;
        }
        outEnd = inBegin;
        
        return false;
    };
    
    lang.mCommentStart = "/*";
    lang.mCommentEnd = "*/";
    lang.mSingleLineComment = "//";
    
    lang.mCaseSensitive = false;
    lang.mAutoIndentation = false;
    lang.mName = "Fountain";
    
    textEditor_.SetLanguageDefinition(lang);
}

void EditorWindow::render() {
    std::string title = windowTitle() + "###Editor" + std::to_string(windowId_);
    
    ImGui::SetNextWindowSize(ImVec2(800, 600), ImGuiCond_FirstUseEver);
    
    if (ImGui::Begin(title.c_str())) {
        // Toolbar
        if (ImGui::Button("Outline")) {
            showOutline_ = !showOutline_;
        }
        ImGui::SameLine();
        
        if (document_ && document_->parser()) {
            ImGui::Text("Scenes: %zu", document_->parser()->numberOfScenes());
        }
        
        ImGui::Separator();
        
        // Main content area
        float availWidth = ImGui::GetContentRegionAvail().x;
        float outlineWidth = showOutline_ ? 250.0f : 0.0f;
        float editorWidth = availWidth - outlineWidth;
        
        if (showOutline_) {
            ImGui::BeginChild("Outline", ImVec2(outlineWidth, -ImGui::GetFrameHeightWithSpacing()), true);
            renderOutlineSidebar();
            ImGui::EndChild();
            
            ImGui::SameLine();
        }
        
        ImGui::BeginChild("Editor", ImVec2(editorWidth, -ImGui::GetFrameHeightWithSpacing()), true);
        renderEditor();
        ImGui::EndChild();
        
        renderStatusBar();
    }
    ImGui::End();
}

void EditorWindow::renderEditor() {
    // Check if text changed
    std::string currentText = textEditor_.GetText();
    if (currentText != lastEditorText_) {
        lastEditorText_ = currentText;
        needsReparse_ = true;
    }
    
    // Reparse if needed
    if (needsReparse_ && document_) {
        document_->setText(currentText);
        needsReparse_ = false;
    }
    
    textEditor_.Render("TextEditor");
}

void EditorWindow::renderOutlineSidebar() {
    if (!document_ || !document_->parser()) {
        ImGui::Text("No document");
        return;
    }
    
    auto& outline = document_->parser()->outline();
    
    std::function<void(const std::vector<std::shared_ptr<OutlineScene>>&)> renderItems;
    renderItems = [&](const std::vector<std::shared_ptr<OutlineScene>>& items) {
        for (const auto& scene : items) {
            ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_OpenOnArrow;
            
            if (scene->children().empty()) {
                flags |= ImGuiTreeNodeFlags_Leaf;
            }
            
            std::string label;
            if (scene->type() == LineType::Section) {
                label = scene->stringForDisplay();
            } else {
                label = scene->sceneNumber() + ". " + scene->stringForDisplay();
            }
            
            // Color indicator
            if (!scene->color().empty()) {
                ImVec4 color = themeManager_->colorForName(scene->color());
                ImGui::PushStyleColor(ImGuiCol_Text, color);
            }
            
            bool open = ImGui::TreeNodeEx(label.c_str(), flags);
            
            if (!scene->color().empty()) {
                ImGui::PopStyleColor();
            }
            
            // Click to navigate
            if (ImGui::IsItemClicked()) {
                auto line = scene->line();
                if (line) {
                    // Find line number and set cursor
                    size_t lineIndex = document_->parser()->indexOfLine(line);
                    if (lineIndex != std::string::npos) {
                        textEditor_.SetCursorPosition(
                            TextEditor::Coordinates(static_cast<int>(lineIndex), 0)
                        );
                    }
                }
            }
            
            if (open) {
                // Show synopsis if present
                for (const auto& synLine : scene->synopsis()) {
                    ImGui::TextColored(
                        ImVec4(0.5f, 0.5f, 0.7f, 1.0f),
                        "  %s", synLine->stringForDisplay().c_str()
                    );
                }
                
                renderItems(scene->children());
                ImGui::TreePop();
            }
        }
    };
    
    renderItems(outline);
}

void EditorWindow::renderStatusBar() {
    auto cursor = textEditor_.GetCursorPosition();
    ImGui::Text("Line: %d  Column: %d", cursor.mLine + 1, cursor.mColumn + 1);
    
    ImGui::SameLine(ImGui::GetWindowWidth() - 200);
    
    if (document_) {
        if (hasUnsavedChanges()) {
            ImGui::Text("Modified");
        } else {
            ImGui::Text("Saved");
        }
    }
}

void EditorWindow::newDocument() {
    document_ = std::make_unique<Document>();
    textEditor_.SetText("");
    lastEditorText_ = "";
}

bool EditorWindow::openDocument(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        return false;
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string content = buffer.str();
    
    document_ = std::make_unique<Document>();
    document_->setFilePath(path);
    document_->setText(content);
    
    textEditor_.SetText(content);
    lastEditorText_ = content;
    
    return true;
}

bool EditorWindow::saveDocument() {
    if (!document_) return false;
    
    if (document_->filePath().empty()) {
        return saveDocumentAs();
    }
    
    // Sync editor to document
    document_->setText(textEditor_.GetText());
    
    std::ofstream file(document_->filePath());
    if (!file.is_open()) {
        return false;
    }
    
    file << document_->text();
    document_->markSaved();
    
    return true;
}

bool EditorWindow::saveDocumentAs() {
    if (!document_) return false;
    
    nfdchar_t* outPath = nullptr;
    nfdfilteritem_t filters[1] = {
        {"Fountain", "fountain"}
    };
    
    nfdresult_t result = NFD_SaveDialog(&outPath, filters, 1, nullptr, "screenplay.fountain");
    
    if (result == NFD_OKAY) {
        document_->setFilePath(outPath);
        NFD_FreePath(outPath);
        return saveDocument();
    }
    
    return false;
}

std::string EditorWindow::windowTitle() const {
    if (!document_) {
        return "Untitled";
    }
    
    std::string title = document_->displayName();
    if (hasUnsavedChanges()) {
        title += " *";
    }
    
    return title;
}

bool EditorWindow::hasUnsavedChanges() const {
    if (!document_) return false;
    return document_->isModified();
}

} // namespace Beat
