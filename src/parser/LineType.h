#pragma once

#include <string>
#include <cstdint>

namespace Beat {

/// Line type enum matching Beat's Fountain parser
/// Some types are only used in static parsing and/or exporting
enum class LineType : uint32_t {
    Empty = 0,
    Section,
    Synopsis,
    TitlePageTitle,
    TitlePageAuthor,
    TitlePageCredit,
    TitlePageSource,
    TitlePageContact,
    TitlePageDraftDate,
    TitlePageUnknown,
    Heading,
    Action,
    Character,
    Parenthetical,
    Dialogue,
    DualDialogueCharacter,
    DualDialogueParenthetical,
    DualDialogue,
    Transition,
    Lyrics,
    PageBreak,
    Centered,
    Shot,
    More,              // Fake element for exporting
    DualDialogueMore,  // Fake element for exporting
    TypeCount          // Max number of line types
};

/// Convert LineType to display string
std::string lineTypeToString(LineType type);

/// Convert LineType to short identifier
std::string lineTypeToIdentifier(LineType type);

/// Check if line type is part of title page
bool isTitlePageType(LineType type);

/// Check if line type is dialogue-related
bool isDialogueType(LineType type);

/// Check if line type is a structural element (section/heading)
bool isStructuralType(LineType type);

/// Check if line type should be visible in outline
bool isOutlineType(LineType type);

} // namespace Beat
