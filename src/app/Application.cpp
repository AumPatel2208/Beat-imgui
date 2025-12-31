#include "app/Application.h"
#include "app/EditorWindow.h"
#include "theme/ThemeManager.h"
#include "document/Document.h"

#include <SDL.h>
#include <imgui.h>
#include <imgui_impl_sdl2.h>
#include <imgui_impl_opengl3.h>
#include <nfd.h>

#if defined(__APPLE__)
#include <OpenGL/gl.h>
#else
#include <GL/gl.h>
#endif

#include <iostream>

namespace Beat {

Application::Application() {
}

Application::~Application() {
    shutdown();
}

bool Application::init() {
    if (!initSDL()) {
        return false;
    }
    
    if (!initImGui()) {
        return false;
    }
    
    // Initialize NFD
    NFD_Init();
    
    // Initialize theme manager
    themeManager_ = std::make_unique<ThemeManager>();
    applyTheme();
    
    // Create initial empty document
    newDocument();
    
    running_ = true;
    return true;
}

bool Application::initSDL() {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0) {
        std::cerr << "SDL_Init Error: " << SDL_GetError() << std::endl;
        return false;
    }
    
    // OpenGL settings
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, 0);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);
    
    SDL_WindowFlags windowFlags = (SDL_WindowFlags)(
        SDL_WINDOW_OPENGL | 
        SDL_WINDOW_RESIZABLE | 
        SDL_WINDOW_ALLOW_HIGHDPI
    );
    
    window_ = SDL_CreateWindow(
        "Beat",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        windowWidth_,
        windowHeight_,
        windowFlags
    );
    
    if (!window_) {
        std::cerr << "SDL_CreateWindow Error: " << SDL_GetError() << std::endl;
        return false;
    }
    
    glContext_ = SDL_GL_CreateContext(window_);
    if (!glContext_) {
        std::cerr << "SDL_GL_CreateContext Error: " << SDL_GetError() << std::endl;
        return false;
    }
    
    SDL_GL_MakeCurrent(window_, glContext_);
    SDL_GL_SetSwapInterval(1); // Enable vsync
    
    return true;
}

bool Application::initImGui() {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    
    // Set up fonts
    // TODO: Load Courier Prime from assets
    io.Fonts->AddFontDefault();
    
    // Initialize ImGui backends
    ImGui_ImplSDL2_InitForOpenGL(window_, glContext_);
    ImGui_ImplOpenGL3_Init("#version 330");
    
    return true;
}

void Application::run() {
    while (running_) {
        processEvents();
        render();
    }
}

void Application::shutdown() {
    // Cleanup NFD
    NFD_Quit();
    
    // Cleanup ImGui
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    ImGui::DestroyContext();
    
    // Cleanup SDL
    if (glContext_) {
        SDL_GL_DeleteContext(glContext_);
        glContext_ = nullptr;
    }
    if (window_) {
        SDL_DestroyWindow(window_);
        window_ = nullptr;
    }
    SDL_Quit();
}

void Application::processEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        ImGui_ImplSDL2_ProcessEvent(&event);
        
        if (event.type == SDL_QUIT) {
            running_ = false;
        }
        
        if (event.type == SDL_WINDOWEVENT && 
            event.window.event == SDL_WINDOWEVENT_CLOSE &&
            event.window.windowID == SDL_GetWindowID(window_)) {
            running_ = false;
        }
        
        // Handle keyboard shortcuts
        if (event.type == SDL_KEYDOWN) {
            bool ctrl = (event.key.keysym.mod & KMOD_CTRL) != 0;
            bool shift = (event.key.keysym.mod & KMOD_SHIFT) != 0;
            
            if (ctrl && !shift) {
                switch (event.key.keysym.sym) {
                    case SDLK_n: newDocument(); break;
                    case SDLK_o: openDocument(); break;
                    case SDLK_s: saveDocument(); break;
                    case SDLK_q: requestQuit(); break;
                    default: break;
                }
            }
            if (ctrl && shift) {
                switch (event.key.keysym.sym) {
                    case SDLK_s: saveDocumentAs(); break;
                    default: break;
                }
            }
        }
    }
}

void Application::render() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplSDL2_NewFrame();
    ImGui::NewFrame();
    
    renderMenuBar();
    
    // Render all editor windows
    for (auto& editor : editorWindows_) {
        editor->render();
    }
    
    // Demo window for development
    // ImGui::ShowDemoWindow();
    
    // Rendering
    ImGui::Render();
    
    int displayW, displayH;
    SDL_GetWindowSize(window_, &displayW, &displayH);
    glViewport(0, 0, displayW, displayH);
    
    auto& colors = themeManager_->currentTheme();
    glClearColor(
        colors.backgroundColor.x,
        colors.backgroundColor.y,
        colors.backgroundColor.z,
        colors.backgroundColor.w
    );
    glClear(GL_COLOR_BUFFER_BIT);
    
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    
    SDL_GL_SwapWindow(window_);
}

void Application::renderMenuBar() {
    if (ImGui::BeginMainMenuBar()) {
        if (ImGui::BeginMenu("File")) {
            if (ImGui::MenuItem("New", "Ctrl+N")) {
                newDocument();
            }
            if (ImGui::MenuItem("Open...", "Ctrl+O")) {
                openDocument();
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Save", "Ctrl+S")) {
                saveDocument();
            }
            if (ImGui::MenuItem("Save As...", "Ctrl+Shift+S")) {
                saveDocumentAs();
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Exit", "Ctrl+Q")) {
                requestQuit();
            }
            ImGui::EndMenu();
        }
        
        if (ImGui::BeginMenu("Edit")) {
            if (ImGui::MenuItem("Undo", "Ctrl+Z")) {
                // Handled by text editor
            }
            if (ImGui::MenuItem("Redo", "Ctrl+Y")) {
                // Handled by text editor
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Cut", "Ctrl+X")) {}
            if (ImGui::MenuItem("Copy", "Ctrl+C")) {}
            if (ImGui::MenuItem("Paste", "Ctrl+V")) {}
            ImGui::EndMenu();
        }
        
        if (ImGui::BeginMenu("View")) {
            if (ImGui::MenuItem("Dark Theme", nullptr, themeManager_->isDarkMode())) {
                themeManager_->setDarkMode(true);
                applyTheme();
            }
            if (ImGui::MenuItem("Light Theme", nullptr, !themeManager_->isDarkMode())) {
                themeManager_->setDarkMode(false);
                applyTheme();
            }
            ImGui::EndMenu();
        }
        
        if (ImGui::BeginMenu("Help")) {
            if (ImGui::MenuItem("About Beat")) {
                // Show about dialog
            }
            ImGui::EndMenu();
        }
        
        ImGui::EndMainMenuBar();
    }
}

void Application::applyTheme() {
    themeManager_->applyToImGui();
}

void Application::newDocument() {
    auto editor = std::make_unique<EditorWindow>(themeManager_.get());
    editor->newDocument();
    editorWindows_.push_back(std::move(editor));
    activeWindowIndex_ = editorWindows_.size() - 1;
}

void Application::openDocument() {
    nfdchar_t* outPath = nullptr;
    nfdfilteritem_t filters[2] = {
        {"Fountain", "fountain"},
        {"All Files", "*"}
    };
    
    nfdresult_t result = NFD_OpenDialog(&outPath, filters, 2, nullptr);
    
    if (result == NFD_OKAY) {
        openDocument(outPath);
        NFD_FreePath(outPath);
    }
}

void Application::openDocument(const std::string& path) {
    auto editor = std::make_unique<EditorWindow>(themeManager_.get());
    if (editor->openDocument(path)) {
        editorWindows_.push_back(std::move(editor));
        activeWindowIndex_ = editorWindows_.size() - 1;
    }
}

void Application::saveDocument() {
    if (activeWindowIndex_ < editorWindows_.size()) {
        editorWindows_[activeWindowIndex_]->saveDocument();
    }
}

void Application::saveDocumentAs() {
    if (activeWindowIndex_ < editorWindows_.size()) {
        editorWindows_[activeWindowIndex_]->saveDocumentAs();
    }
}

Document* Application::currentDocument() {
    if (activeWindowIndex_ < editorWindows_.size()) {
        return editorWindows_[activeWindowIndex_]->document();
    }
    return nullptr;
}

} // namespace Beat
