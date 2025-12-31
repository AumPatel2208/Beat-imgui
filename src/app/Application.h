#pragma once

#include <string>
#include <memory>
#include <vector>

struct SDL_Window;
union SDL_Event;
typedef void* SDL_GLContext;

namespace Beat {

class EditorWindow;
class ThemeManager;
class Document;

/// Main application class
class Application {
public:
    Application();
    ~Application();
    
    /// Initialize the application
    bool init();
    
    /// Run the main loop
    void run();
    
    /// Shutdown the application
    void shutdown();
    
    /// Request application exit
    void requestQuit() { running_ = false; }
    
    /// Get the theme manager
    ThemeManager* themeManager() { return themeManager_.get(); }
    
    /// Create a new document
    void newDocument();
    
    /// Open a document from file
    void openDocument();
    void openDocument(const std::string& path);
    
    /// Save the current document
    void saveDocument();
    void saveDocumentAs();
    
    /// Get current document
    Document* currentDocument();
    
private:
    bool initSDL();
    bool initImGui();
    void processEvents();
    void render();
    void renderMenuBar();
    
    void applyTheme();
    
private:
    SDL_Window* window_ = nullptr;
    SDL_GLContext glContext_ = nullptr;
    
    bool running_ = false;
    int windowWidth_ = 1280;
    int windowHeight_ = 720;
    
    std::unique_ptr<ThemeManager> themeManager_;
    std::vector<std::unique_ptr<EditorWindow>> editorWindows_;
    
    size_t activeWindowIndex_ = 0;
};

} // namespace Beat
