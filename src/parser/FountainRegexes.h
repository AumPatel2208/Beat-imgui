#pragma once

#include <string>
#include <regex>

namespace Beat {

/// Fountain regex patterns
/// Ported from Beat's FountainRegexes.h/FountainRegexes.m
/// Original copyright (c) 2012-2013 Nima Yousefi & John August

namespace FountainRegex {

// Scene heading - INT./EXT./EST./I./E. etc.
// Note: C++ regex doesn't support lookbehind, so patterns are adjusted
inline const std::string SCENE_HEADER_PATTERN = 
    "^\\s*([iI][nN][tT]|[eE][xX][tT]|[eE][sS][tT]|[iI]\\.?/[eE]\\.?)[\\.\\s]";

// Forced scene heading with .
inline const std::string FORCED_HEADING_PATTERN = "^\\.([^.].*)";

// Character cue - UPPERCASE name, may have (extension)
inline const std::string CHARACTER_CUE_PATTERN = 
    "^\\s*[A-Z][A-Z0-9 _'\\-\\.]*(?:\\s*\\([^)]+\\))?\\s*\\^?\\s*$";

// Forced character with @
inline const std::string FORCED_CHARACTER_PATTERN = "^@(.+)";

// Parenthetical - (text)
inline const std::string PARENTHETICAL_PATTERN = "^\\s*\\(.*\\)\\s*$";

// Transition - TO:, FADE OUT., CUT TO:, etc.
inline const std::string TRANSITION_PATTERN = 
    "^\\s*([A-Z ]+TO:|FADE TO BLACK\\.|FADE OUT\\.|CUT TO BLACK\\.)\\s*$";

// Forced transition with >
inline const std::string FORCED_TRANSITION_PATTERN = "^>([^<].*)$";

// Centered text >text<
inline const std::string CENTERED_PATTERN = "^>(.+)<\\s*$";

// Section heading # ## ###
inline const std::string SECTION_PATTERN = "^(#{1,6})\\s*(.*)";

// Synopsis = text
inline const std::string SYNOPSIS_PATTERN = "^=([^=].*)$";

// Page break ===
inline const std::string PAGE_BREAK_PATTERN = "^\\s*={3,}\\s*$";

// Scene number #number#
inline const std::string SCENE_NUMBER_PATTERN = "#([0-9A-Za-z\\.\\-]+)#\\s*$";

// Title page key: value
inline const std::string TITLE_PAGE_KEY_PATTERN = "^([A-Za-z][A-Za-z0-9 ]*):(.*)$";

// Dual dialogue marker ^
inline const std::string DUAL_DIALOGUE_PATTERN = "\\^\\s*$";

// Lyrics ~ text
inline const std::string LYRICS_PATTERN = "^~(.*)";

// Shot (uppercase line ending with :)
inline const std::string SHOT_PATTERN = "^[A-Z][A-Z0-9 ]*:$";

// Block comment /* */
inline const std::string BLOCK_COMMENT_OPEN = "/\\*";
inline const std::string BLOCK_COMMENT_CLOSE = "\\*/";

// Note [[text]]
inline const std::string NOTE_OPEN = "\\[\\[";
inline const std::string NOTE_CLOSE = "\\]\\]";
inline const std::string NOTE_PATTERN = "\\[\\[([^\\]]*?)\\]\\]";

// Formatting patterns
inline const std::string BOLD_ITALIC_PATTERN = "\\*{3}(.+?)\\*{3}";
inline const std::string BOLD_PATTERN = "\\*{2}(.+?)\\*{2}";
inline const std::string ITALIC_PATTERN = "\\*([^*]+)\\*";
inline const std::string UNDERLINE_PATTERN = "_(.+?)_";
inline const std::string HIGHLIGHT_PATTERN = "\\{\\{(.+?)\\}\\}";
inline const std::string STRIKEOUT_PATTERN = "\\{\\-(.+?)\\-\\}";

// Macro pattern {{macro}}
inline const std::string MACRO_PATTERN = "\\{\\{([^}]+)\\}\\}";

// Color note pattern [[color COLOR_NAME]]
inline const std::string COLOR_PATTERN = "\\[\\[\\s*[Cc][Oo][Ll][Oo][Rr]\\s+([A-Za-z]+)\\s*\\]\\]";

// Marker pattern [[marker COLOR: description]]
inline const std::string MARKER_PATTERN = 
    "\\[\\[\\s*[Mm][Aa][Rr][Kk][Ee][Rr]\\s+([A-Za-z]+)(?:\\s*:\\s*(.*))?\\]\\]";

// Beat/storyline pattern [[beat STORYLINE]]
inline const std::string BEAT_PATTERN = "\\[\\[\\s*[Bb][Ee][Aa][Tt]\\s+(.+?)\\]\\]";

/// Helper class for regex operations
class Patterns {
public:
    static Patterns& instance();
    
    bool matchesSceneHeading(const std::string& line) const;
    bool matchesForcedHeading(const std::string& line) const;
    bool matchesCharacter(const std::string& line) const;
    bool matchesForcedCharacter(const std::string& line) const;
    bool matchesParenthetical(const std::string& line) const;
    bool matchesTransition(const std::string& line) const;
    bool matchesForcedTransition(const std::string& line) const;
    bool matchesCentered(const std::string& line) const;
    bool matchesSection(const std::string& line, int* outDepth = nullptr) const;
    bool matchesSynopsis(const std::string& line) const;
    bool matchesPageBreak(const std::string& line) const;
    bool matchesLyrics(const std::string& line) const;
    bool matchesShot(const std::string& line) const;
    bool matchesTitlePageKey(const std::string& line) const;
    bool matchesDualDialogue(const std::string& line) const;
    
    std::string extractSceneNumber(const std::string& line) const;
    std::string extractTitlePageKey(const std::string& line) const;
    std::string extractTitlePageValue(const std::string& line) const;
    
private:
    Patterns();
    
    std::regex sceneHeadingRegex_;
    std::regex forcedHeadingRegex_;
    std::regex characterRegex_;
    std::regex forcedCharacterRegex_;
    std::regex parentheticalRegex_;
    std::regex transitionRegex_;
    std::regex forcedTransitionRegex_;
    std::regex centeredRegex_;
    std::regex sectionRegex_;
    std::regex synopsisRegex_;
    std::regex pageBreakRegex_;
    std::regex lyricsRegex_;
    std::regex shotRegex_;
    std::regex titlePageKeyRegex_;
    std::regex dualDialogueRegex_;
    std::regex sceneNumberRegex_;
};

} // namespace FountainRegex

} // namespace Beat
