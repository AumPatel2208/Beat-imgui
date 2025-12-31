#pragma once

#include <string>
#include <memory>

#include <TextEditor.h>

namespace Beat {

class Document;
class ThemeManager;

/// Editor window containing the text editor and sidebar
class EditorWindow {
public:
    explicit EditorWindow(ThemeManager* themeManager);
    ~EditorWindow();
    
    /// Render the editor window
    void render();
    
    /// Create a new empty document
    void newDocument();
    
    /// Open a document from file
    bool openDocument(const std::string& path);
    
    /// Save the current document
    bool saveDocument();
    
    /// Save the document to a new path
    bool saveDocumentAs();
    
    /// Get the current document
    Document* document() { return document_.get(); }
    
    /// Get the window title
    std::string windowTitle() const;
    
    /// Check if document has unsaved changes
    bool hasUnsavedChanges() const;
    
private:
    void setupEditor();
    void setupFountainLanguage();
    void syncEditorToDocument();
    void syncDocumentToEditor();
    
    void renderEditor();
    void renderOutlineSidebar();
    void renderStatusBar();
    
private:
    std::unique_ptr<Document> document_;
    TextEditor textEditor_;
    ThemeManager* themeManager_;
    
    bool showOutline_ = true;
    bool editorFocused_ = false;
    
    int windowId_;
    static int s_windowCounter;
    
    // Cached state
    std::string lastEditorText_;
    bool needsReparse_ = false;
};

} // namespace Beat
