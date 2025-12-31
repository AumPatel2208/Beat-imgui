#include "theme/ThemeManager.h"
#include <algorithm>
#include <cctype>

namespace Beat {

ThemeManager::ThemeManager() {
    setupDarkTheme();
    setupLightTheme();
    setupSceneColors();
}

void ThemeManager::setupDarkTheme() {
    darkTheme_.backgroundColor = ImVec4(0.10f, 0.10f, 0.10f, 1.0f);
    darkTheme_.textColor = ImVec4(0.90f, 0.90f, 0.90f, 1.0f);
    darkTheme_.marginColor = ImVec4(0.15f, 0.15f, 0.15f, 1.0f);
    darkTheme_.selectionColor = ImVec4(0.30f, 0.40f, 0.60f, 0.50f);
    darkTheme_.caretColor = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
    
    darkTheme_.headingColor = ImVec4(0.40f, 0.70f, 1.0f, 1.0f);
    darkTheme_.characterColor = ImVec4(0.90f, 0.70f, 0.30f, 1.0f);
    darkTheme_.dialogueColor = ImVec4(0.85f, 0.85f, 0.85f, 1.0f);
    darkTheme_.parentheticalColor = ImVec4(0.70f, 0.70f, 0.70f, 1.0f);
    darkTheme_.transitionColor = ImVec4(0.60f, 0.60f, 0.90f, 1.0f);
    darkTheme_.actionColor = ImVec4(0.80f, 0.80f, 0.80f, 1.0f);
    
    darkTheme_.sectionColor = ImVec4(0.50f, 0.80f, 0.50f, 1.0f);
    darkTheme_.synopsisColor = ImVec4(0.50f, 0.50f, 0.80f, 1.0f);
    
    darkTheme_.commentColor = ImVec4(0.50f, 0.50f, 0.50f, 1.0f);
    darkTheme_.noteColor = ImVec4(0.60f, 0.60f, 0.40f, 1.0f);
    
    darkTheme_.outlineBackgroundColor = ImVec4(0.12f, 0.12f, 0.12f, 1.0f);
    darkTheme_.outlineHighlightColor = ImVec4(0.20f, 0.30f, 0.40f, 1.0f);
    darkTheme_.outlineSceneNumberColor = ImVec4(0.50f, 0.50f, 0.50f, 1.0f);
}

void ThemeManager::setupLightTheme() {
    lightTheme_.backgroundColor = ImVec4(0.98f, 0.98f, 0.96f, 1.0f);
    lightTheme_.textColor = ImVec4(0.10f, 0.10f, 0.10f, 1.0f);
    lightTheme_.marginColor = ImVec4(0.92f, 0.92f, 0.90f, 1.0f);
    lightTheme_.selectionColor = ImVec4(0.60f, 0.75f, 0.95f, 0.50f);
    lightTheme_.caretColor = ImVec4(0.0f, 0.0f, 0.0f, 1.0f);
    
    lightTheme_.headingColor = ImVec4(0.10f, 0.40f, 0.70f, 1.0f);
    lightTheme_.characterColor = ImVec4(0.60f, 0.40f, 0.10f, 1.0f);
    lightTheme_.dialogueColor = ImVec4(0.15f, 0.15f, 0.15f, 1.0f);
    lightTheme_.parentheticalColor = ImVec4(0.40f, 0.40f, 0.40f, 1.0f);
    lightTheme_.transitionColor = ImVec4(0.30f, 0.30f, 0.60f, 1.0f);
    lightTheme_.actionColor = ImVec4(0.20f, 0.20f, 0.20f, 1.0f);
    
    lightTheme_.sectionColor = ImVec4(0.20f, 0.50f, 0.20f, 1.0f);
    lightTheme_.synopsisColor = ImVec4(0.30f, 0.30f, 0.60f, 1.0f);
    
    lightTheme_.commentColor = ImVec4(0.50f, 0.50f, 0.50f, 1.0f);
    lightTheme_.noteColor = ImVec4(0.50f, 0.50f, 0.30f, 1.0f);
    
    lightTheme_.outlineBackgroundColor = ImVec4(0.95f, 0.95f, 0.93f, 1.0f);
    lightTheme_.outlineHighlightColor = ImVec4(0.80f, 0.85f, 0.95f, 1.0f);
    lightTheme_.outlineSceneNumberColor = ImVec4(0.50f, 0.50f, 0.50f, 1.0f);
}

void ThemeManager::setupSceneColors() {
    // Standard Beat scene colors
    sceneColors_["red"] = ImVec4(0.90f, 0.30f, 0.30f, 1.0f);
    sceneColors_["blue"] = ImVec4(0.30f, 0.50f, 0.90f, 1.0f);
    sceneColors_["green"] = ImVec4(0.30f, 0.80f, 0.40f, 1.0f);
    sceneColors_["yellow"] = ImVec4(0.90f, 0.85f, 0.30f, 1.0f);
    sceneColors_["orange"] = ImVec4(0.95f, 0.60f, 0.20f, 1.0f);
    sceneColors_["pink"] = ImVec4(0.95f, 0.50f, 0.70f, 1.0f);
    sceneColors_["purple"] = ImVec4(0.70f, 0.40f, 0.90f, 1.0f);
    sceneColors_["cyan"] = ImVec4(0.30f, 0.85f, 0.85f, 1.0f);
    sceneColors_["brown"] = ImVec4(0.60f, 0.40f, 0.25f, 1.0f);
    sceneColors_["magenta"] = ImVec4(0.85f, 0.30f, 0.70f, 1.0f);
    sceneColors_["gray"] = ImVec4(0.50f, 0.50f, 0.50f, 1.0f);
    sceneColors_["grey"] = ImVec4(0.50f, 0.50f, 0.50f, 1.0f);
}

void ThemeManager::setDarkMode(bool dark) {
    darkMode_ = dark;
    applyToImGui();
}

void ThemeManager::applyToImGui() {
    ImGuiStyle& style = ImGui::GetStyle();
    const ThemeColors& theme = currentTheme();
    
    // Window
    style.WindowRounding = 4.0f;
    style.WindowBorderSize = 1.0f;
    style.WindowPadding = ImVec2(8, 8);
    
    // Frame
    style.FrameRounding = 2.0f;
    style.FramePadding = ImVec2(4, 3);
    
    // Scrollbar
    style.ScrollbarSize = 12.0f;
    style.ScrollbarRounding = 2.0f;
    
    // Colors
    ImVec4* colors = style.Colors;
    
    colors[ImGuiCol_WindowBg] = theme.backgroundColor;
    colors[ImGuiCol_ChildBg] = theme.backgroundColor;
    colors[ImGuiCol_PopupBg] = theme.marginColor;
    
    colors[ImGuiCol_Text] = theme.textColor;
    colors[ImGuiCol_TextDisabled] = ImVec4(
        theme.textColor.x * 0.5f,
        theme.textColor.y * 0.5f,
        theme.textColor.z * 0.5f,
        1.0f
    );
    
    colors[ImGuiCol_Border] = ImVec4(
        theme.marginColor.x * 1.2f,
        theme.marginColor.y * 1.2f,
        theme.marginColor.z * 1.2f,
        1.0f
    );
    
    colors[ImGuiCol_FrameBg] = theme.marginColor;
    colors[ImGuiCol_FrameBgHovered] = ImVec4(
        theme.marginColor.x * 1.3f,
        theme.marginColor.y * 1.3f,
        theme.marginColor.z * 1.3f,
        1.0f
    );
    colors[ImGuiCol_FrameBgActive] = ImVec4(
        theme.marginColor.x * 1.5f,
        theme.marginColor.y * 1.5f,
        theme.marginColor.z * 1.5f,
        1.0f
    );
    
    colors[ImGuiCol_TitleBg] = theme.marginColor;
    colors[ImGuiCol_TitleBgActive] = ImVec4(
        theme.marginColor.x * 1.2f,
        theme.marginColor.y * 1.2f,
        theme.marginColor.z * 1.2f,
        1.0f
    );
    colors[ImGuiCol_TitleBgCollapsed] = theme.marginColor;
    
    colors[ImGuiCol_MenuBarBg] = theme.marginColor;
    
    colors[ImGuiCol_ScrollbarBg] = theme.backgroundColor;
    colors[ImGuiCol_ScrollbarGrab] = theme.marginColor;
    colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(
        theme.marginColor.x * 1.3f,
        theme.marginColor.y * 1.3f,
        theme.marginColor.z * 1.3f,
        1.0f
    );
    colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(
        theme.marginColor.x * 1.5f,
        theme.marginColor.y * 1.5f,
        theme.marginColor.z * 1.5f,
        1.0f
    );
    
    // Accent color (use heading color as accent)
    colors[ImGuiCol_Button] = ImVec4(
        theme.headingColor.x * 0.6f,
        theme.headingColor.y * 0.6f,
        theme.headingColor.z * 0.6f,
        1.0f
    );
    colors[ImGuiCol_ButtonHovered] = ImVec4(
        theme.headingColor.x * 0.8f,
        theme.headingColor.y * 0.8f,
        theme.headingColor.z * 0.8f,
        1.0f
    );
    colors[ImGuiCol_ButtonActive] = theme.headingColor;
    
    colors[ImGuiCol_Header] = theme.selectionColor;
    colors[ImGuiCol_HeaderHovered] = ImVec4(
        theme.selectionColor.x * 1.2f,
        theme.selectionColor.y * 1.2f,
        theme.selectionColor.z * 1.2f,
        theme.selectionColor.w
    );
    colors[ImGuiCol_HeaderActive] = ImVec4(
        theme.selectionColor.x * 1.4f,
        theme.selectionColor.y * 1.4f,
        theme.selectionColor.z * 1.4f,
        theme.selectionColor.w
    );
    
    colors[ImGuiCol_Tab] = theme.marginColor;
    colors[ImGuiCol_TabHovered] = theme.selectionColor;
    colors[ImGuiCol_TabActive] = ImVec4(
        theme.headingColor.x * 0.5f,
        theme.headingColor.y * 0.5f,
        theme.headingColor.z * 0.5f,
        1.0f
    );
    colors[ImGuiCol_TabUnfocused] = theme.marginColor;
    colors[ImGuiCol_TabUnfocusedActive] = theme.marginColor;
    
#ifdef ImGuiCol_DockingPreview
    colors[ImGuiCol_DockingPreview] = theme.headingColor;
    colors[ImGuiCol_DockingEmptyBg] = theme.backgroundColor;
#endif
}

TextEditor::Palette ThemeManager::editorPalette() const {
    const ThemeColors& theme = currentTheme();
    
    TextEditor::Palette palette;
    
    // Convert ImVec4 to ImU32
    auto toU32 = [](const ImVec4& v) -> ImU32 {
        return IM_COL32(
            static_cast<int>(v.x * 255),
            static_cast<int>(v.y * 255),
            static_cast<int>(v.z * 255),
            static_cast<int>(v.w * 255)
        );
    };
    
    palette[static_cast<size_t>(TextEditor::PaletteIndex::Default)] = toU32(theme.textColor);
    palette[static_cast<size_t>(TextEditor::PaletteIndex::Keyword)] = toU32(theme.headingColor);
    palette[static_cast<size_t>(TextEditor::PaletteIndex::Number)] = toU32(theme.textColor);
    palette[static_cast<size_t>(TextEditor::PaletteIndex::String)] = toU32(theme.characterColor);
    palette[static_cast<size_t>(TextEditor::PaletteIndex::CharLiteral)] = toU32(theme.dialogueColor);
    palette[static_cast<size_t>(TextEditor::PaletteIndex::Punctuation)] = toU32(theme.textColor);
    palette[static_cast<size_t>(TextEditor::PaletteIndex::Preprocessor)] = toU32(theme.transitionColor);
    palette[static_cast<size_t>(TextEditor::PaletteIndex::Identifier)] = toU32(theme.textColor);
    palette[static_cast<size_t>(TextEditor::PaletteIndex::KnownIdentifier)] = toU32(theme.characterColor);
    palette[static_cast<size_t>(TextEditor::PaletteIndex::PreprocIdentifier)] = toU32(theme.sectionColor);
    palette[static_cast<size_t>(TextEditor::PaletteIndex::Comment)] = toU32(theme.commentColor);
    palette[static_cast<size_t>(TextEditor::PaletteIndex::MultiLineComment)] = toU32(theme.commentColor);
    palette[static_cast<size_t>(TextEditor::PaletteIndex::Background)] = toU32(theme.backgroundColor);
    palette[static_cast<size_t>(TextEditor::PaletteIndex::Cursor)] = toU32(theme.caretColor);
    palette[static_cast<size_t>(TextEditor::PaletteIndex::Selection)] = toU32(theme.selectionColor);
    palette[static_cast<size_t>(TextEditor::PaletteIndex::ErrorMarker)] = toU32(ImVec4(0.9f, 0.2f, 0.2f, 0.5f));
    palette[static_cast<size_t>(TextEditor::PaletteIndex::Breakpoint)] = toU32(ImVec4(0.8f, 0.3f, 0.3f, 1.0f));
    palette[static_cast<size_t>(TextEditor::PaletteIndex::LineNumber)] = toU32(theme.outlineSceneNumberColor);
    palette[static_cast<size_t>(TextEditor::PaletteIndex::CurrentLineFill)] = toU32(ImVec4(
        theme.marginColor.x * 1.1f,
        theme.marginColor.y * 1.1f,
        theme.marginColor.z * 1.1f,
        0.3f
    ));
    palette[static_cast<size_t>(TextEditor::PaletteIndex::CurrentLineFillInactive)] = toU32(ImVec4(
        theme.marginColor.x,
        theme.marginColor.y,
        theme.marginColor.z,
        0.2f
    ));
    palette[static_cast<size_t>(TextEditor::PaletteIndex::CurrentLineEdge)] = toU32(ImVec4(
        theme.marginColor.x * 1.3f,
        theme.marginColor.y * 1.3f,
        theme.marginColor.z * 1.3f,
        0.5f
    ));
    
    return palette;
}

ImVec4 ThemeManager::colorForName(const std::string& name) const {
    // Convert to lowercase for lookup
    std::string lower = name;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    
    auto it = sceneColors_.find(lower);
    if (it != sceneColors_.end()) {
        return it->second;
    }
    
    // Default color
    return currentTheme().textColor;
}

} // namespace Beat
