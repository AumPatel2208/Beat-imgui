#include "parser/FountainRegexes.h"
#include <algorithm>
#include <cctype>

namespace Beat {
namespace FountainRegex {

Patterns& Patterns::instance() {
    static Patterns instance;
    return instance;
}

Patterns::Patterns()
    : sceneHeadingRegex_(SCENE_HEADER_PATTERN, std::regex::icase)
    , forcedHeadingRegex_(FORCED_HEADING_PATTERN)
    , characterRegex_(CHARACTER_CUE_PATTERN)
    , forcedCharacterRegex_(FORCED_CHARACTER_PATTERN)
    , parentheticalRegex_(PARENTHETICAL_PATTERN)
    , transitionRegex_(TRANSITION_PATTERN)
    , forcedTransitionRegex_(FORCED_TRANSITION_PATTERN)
    , centeredRegex_(CENTERED_PATTERN)
    , sectionRegex_(SECTION_PATTERN)
    , synopsisRegex_(SYNOPSIS_PATTERN)
    , pageBreakRegex_(PAGE_BREAK_PATTERN)
    , lyricsRegex_(LYRICS_PATTERN)
    , shotRegex_(SHOT_PATTERN)
    , titlePageKeyRegex_(TITLE_PAGE_KEY_PATTERN)
    , dualDialogueRegex_(DUAL_DIALOGUE_PATTERN)
    , sceneNumberRegex_(SCENE_NUMBER_PATTERN)
{
}

bool Patterns::matchesSceneHeading(const std::string& line) const {
    return std::regex_search(line, sceneHeadingRegex_);
}

bool Patterns::matchesForcedHeading(const std::string& line) const {
    return std::regex_match(line, forcedHeadingRegex_);
}

bool Patterns::matchesCharacter(const std::string& line) const {
    if (line.empty()) return false;
    
    // Must have at least one letter
    bool hasLetter = false;
    for (char c : line) {
        if (std::isalpha(static_cast<unsigned char>(c))) {
            hasLetter = true;
            break;
        }
    }
    if (!hasLetter) return false;
    
    return std::regex_match(line, characterRegex_);
}

bool Patterns::matchesForcedCharacter(const std::string& line) const {
    return !line.empty() && line[0] == '@';
}

bool Patterns::matchesParenthetical(const std::string& line) const {
    return std::regex_match(line, parentheticalRegex_);
}

bool Patterns::matchesTransition(const std::string& line) const {
    return std::regex_match(line, transitionRegex_);
}

bool Patterns::matchesForcedTransition(const std::string& line) const {
    if (line.empty()) return false;
    // > but not ><
    if (line[0] != '>') return false;
    if (line.length() > 1 && line.back() == '<') return false;
    return true;
}

bool Patterns::matchesCentered(const std::string& line) const {
    return std::regex_match(line, centeredRegex_);
}

bool Patterns::matchesSection(const std::string& line, int* outDepth) const {
    std::smatch match;
    if (std::regex_match(line, match, sectionRegex_)) {
        if (outDepth) {
            *outDepth = static_cast<int>(match[1].length());
        }
        return true;
    }
    return false;
}

bool Patterns::matchesSynopsis(const std::string& line) const {
    return std::regex_match(line, synopsisRegex_);
}

bool Patterns::matchesPageBreak(const std::string& line) const {
    return std::regex_match(line, pageBreakRegex_);
}

bool Patterns::matchesLyrics(const std::string& line) const {
    return !line.empty() && line[0] == '~';
}

bool Patterns::matchesShot(const std::string& line) const {
    return std::regex_match(line, shotRegex_);
}

bool Patterns::matchesTitlePageKey(const std::string& line) const {
    return std::regex_match(line, titlePageKeyRegex_);
}

bool Patterns::matchesDualDialogue(const std::string& line) const {
    return std::regex_search(line, dualDialogueRegex_);
}

std::string Patterns::extractSceneNumber(const std::string& line) const {
    std::smatch match;
    if (std::regex_search(line, match, sceneNumberRegex_)) {
        return match[1].str();
    }
    return "";
}

std::string Patterns::extractTitlePageKey(const std::string& line) const {
    std::smatch match;
    if (std::regex_match(line, match, titlePageKeyRegex_)) {
        std::string key = match[1].str();
        // Convert to lowercase
        std::transform(key.begin(), key.end(), key.begin(), ::tolower);
        return key;
    }
    return "";
}

std::string Patterns::extractTitlePageValue(const std::string& line) const {
    std::smatch match;
    if (std::regex_match(line, match, titlePageKeyRegex_)) {
        std::string value = match[2].str();
        // Trim leading whitespace
        size_t start = value.find_first_not_of(" \t");
        if (start != std::string::npos) {
            return value.substr(start);
        }
        return "";
    }
    return "";
}

} // namespace FountainRegex
} // namespace Beat
