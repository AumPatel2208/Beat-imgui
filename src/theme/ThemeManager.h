#pragma once

#include <imgui.h>
#include <TextEditor.h>
#include <string>
#include <map>

namespace Beat {

/// Theme colors structure
struct ThemeColors {
    ImVec4 backgroundColor{0.1f, 0.1f, 0.1f, 1.0f};
    ImVec4 textColor{0.9f, 0.9f, 0.9f, 1.0f};
    ImVec4 marginColor{0.15f, 0.15f, 0.15f, 1.0f};
    ImVec4 selectionColor{0.3f, 0.4f, 0.6f, 0.5f};
    ImVec4 caretColor{1.0f, 1.0f, 1.0f, 1.0f};
    
    // Screenplay elements
    ImVec4 headingColor{0.4f, 0.7f, 1.0f, 1.0f};
    ImVec4 characterColor{0.9f, 0.7f, 0.3f, 1.0f};
    ImVec4 dialogueColor{0.85f, 0.85f, 0.85f, 1.0f};
    ImVec4 parentheticalColor{0.7f, 0.7f, 0.7f, 1.0f};
    ImVec4 transitionColor{0.6f, 0.6f, 0.9f, 1.0f};
    ImVec4 actionColor{0.8f, 0.8f, 0.8f, 1.0f};
    
    // Structural elements
    ImVec4 sectionColor{0.5f, 0.8f, 0.5f, 1.0f};
    ImVec4 synopsisColor{0.5f, 0.5f, 0.8f, 1.0f};
    
    // Comments and notes
    ImVec4 commentColor{0.5f, 0.5f, 0.5f, 1.0f};
    ImVec4 noteColor{0.6f, 0.6f, 0.4f, 1.0f};
    
    // Formatting
    ImVec4 boldColor{1.0f, 1.0f, 1.0f, 1.0f};
    ImVec4 italicColor{0.9f, 0.9f, 0.9f, 1.0f};
    
    // Outline
    ImVec4 outlineBackgroundColor{0.12f, 0.12f, 0.12f, 1.0f};
    ImVec4 outlineHighlightColor{0.2f, 0.3f, 0.4f, 1.0f};
    ImVec4 outlineSceneNumberColor{0.5f, 0.5f, 0.5f, 1.0f};
};

/// Theme manager - handles dark/light themes and ImGui styling
class ThemeManager {
public:
    ThemeManager();
    
    /// Apply current theme to ImGui
    void applyToImGui();
    
    /// Get current theme colors
    const ThemeColors& currentTheme() const { return darkMode_ ? darkTheme_ : lightTheme_; }
    
    /// Dark mode
    bool isDarkMode() const { return darkMode_; }
    void setDarkMode(bool dark);
    void toggleDarkMode() { setDarkMode(!darkMode_); }
    
    /// Get TextEditor palette
    TextEditor::Palette editorPalette() const;
    
    /// Get color for scene color name
    ImVec4 colorForName(const std::string& name) const;
    
private:
    void setupDarkTheme();
    void setupLightTheme();
    void setupSceneColors();
    
private:
    bool darkMode_ = true;
    ThemeColors darkTheme_;
    ThemeColors lightTheme_;
    
    std::map<std::string, ImVec4> sceneColors_;
};

} // namespace Beat
