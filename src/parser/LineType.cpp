#include "parser/LineType.h"

namespace Beat {

std::string lineTypeToString(LineType type) {
    switch (type) {
        case LineType::Empty: return "Empty";
        case LineType::Section: return "Section";
        case LineType::Synopsis: return "Synopsis";
        case LineType::TitlePageTitle: return "Title";
        case LineType::TitlePageAuthor: return "Author";
        case LineType::TitlePageCredit: return "Credit";
        case LineType::TitlePageSource: return "Source";
        case LineType::TitlePageContact: return "Contact";
        case LineType::TitlePageDraftDate: return "Draft Date";
        case LineType::TitlePageUnknown: return "Title Page";
        case LineType::Heading: return "Scene Heading";
        case LineType::Action: return "Action";
        case LineType::Character: return "Character";
        case LineType::Parenthetical: return "Parenthetical";
        case LineType::Dialogue: return "Dialogue";
        case LineType::DualDialogueCharacter: return "Dual Dialogue Character";
        case LineType::DualDialogueParenthetical: return "Dual Dialogue Parenthetical";
        case LineType::DualDialogue: return "Dual Dialogue";
        case LineType::Transition: return "Transition";
        case LineType::Lyrics: return "Lyrics";
        case LineType::PageBreak: return "Page Break";
        case LineType::Centered: return "Centered";
        case LineType::Shot: return "Shot";
        case LineType::More: return "More";
        case LineType::DualDialogueMore: return "Dual Dialogue More";
        case LineType::TypeCount: return "";
    }
    return "";
}

std::string lineTypeToIdentifier(LineType type) {
    switch (type) {
        case LineType::Empty: return "empty";
        case LineType::Section: return "section";
        case LineType::Synopsis: return "synopsis";
        case LineType::TitlePageTitle: return "title";
        case LineType::TitlePageAuthor: return "author";
        case LineType::TitlePageCredit: return "credit";
        case LineType::TitlePageSource: return "source";
        case LineType::TitlePageContact: return "contact";
        case LineType::TitlePageDraftDate: return "draft_date";
        case LineType::TitlePageUnknown: return "title_page";
        case LineType::Heading: return "heading";
        case LineType::Action: return "action";
        case LineType::Character: return "character";
        case LineType::Parenthetical: return "parenthetical";
        case LineType::Dialogue: return "dialogue";
        case LineType::DualDialogueCharacter: return "dual_character";
        case LineType::DualDialogueParenthetical: return "dual_parenthetical";
        case LineType::DualDialogue: return "dual_dialogue";
        case LineType::Transition: return "transition";
        case LineType::Lyrics: return "lyrics";
        case LineType::PageBreak: return "page_break";
        case LineType::Centered: return "centered";
        case LineType::Shot: return "shot";
        case LineType::More: return "more";
        case LineType::DualDialogueMore: return "dual_more";
        case LineType::TypeCount: return "";
    }
    return "";
}

bool isTitlePageType(LineType type) {
    return type == LineType::TitlePageTitle ||
           type == LineType::TitlePageAuthor ||
           type == LineType::TitlePageCredit ||
           type == LineType::TitlePageSource ||
           type == LineType::TitlePageContact ||
           type == LineType::TitlePageDraftDate ||
           type == LineType::TitlePageUnknown;
}

bool isDialogueType(LineType type) {
    return type == LineType::Character ||
           type == LineType::Parenthetical ||
           type == LineType::Dialogue ||
           type == LineType::DualDialogueCharacter ||
           type == LineType::DualDialogueParenthetical ||
           type == LineType::DualDialogue;
}

bool isStructuralType(LineType type) {
    return type == LineType::Section ||
           type == LineType::Heading;
}

bool isOutlineType(LineType type) {
    return type == LineType::Section ||
           type == LineType::Heading ||
           type == LineType::Synopsis;
}

} // namespace Beat
