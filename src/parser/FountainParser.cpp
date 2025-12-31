#include "parser/FountainParser.h"
#include <algorithm>
#include <sstream>
#include <cctype>
#include <regex>

namespace Beat {

FountainParser::FountainParser()
    : patterns_(FountainRegex::Patterns::instance()) {
}

FountainParser::FountainParser(const std::string& text)
    : patterns_(FountainRegex::Patterns::instance()) {
    parseText(text);
}

FountainParser::FountainParser(const std::string& text, FountainParserDelegate* delegate)
    : delegate_(delegate)
    , patterns_(FountainRegex::Patterns::instance()) {
    parseText(text);
}

void FountainParser::parseText(const std::string& text) {
    lines_.clear();
    outline_.clear();
    titlePage_.clear();
    changedIndices_.clear();
    outlineChanges_.clear();
    hasTitlePage_ = false;
    firstTime_ = true;
    
    parseTextInternal(text);
    firstTime_ = false;
}

void FountainParser::parseTextInternal(const std::string& text) {
    // Split into lines
    std::vector<std::string> rawLines = splitIntoLines(text);
    
    size_t position = 0;
    std::shared_ptr<Line> previousLine = nullptr;
    
    for (const auto& rawLine : rawLines) {
        auto line = std::make_shared<Line>(rawLine, position);
        
        // Parse line type
        parseLine(line, previousLine);
        
        lines_.push_back(line);
        changedIndices_.push_back(lines_.size() - 1);
        
        position += rawLine.length() + 1; // +1 for newline
        previousLine = line;
    }
    
    // Parse title page if present
    parseTitlePage();
    
    // Build outline
    updateOutline();
    
    // Update scene numbers
    updateSceneNumbers();
}

void FountainParser::parseLine(std::shared_ptr<Line> line, std::shared_ptr<Line> previousLine) {
    line->setType(parseLineType(line, previousLine));
    parseFormatting(line);
    parseNotes(line);
}

LineType FountainParser::parseLineType(std::shared_ptr<Line> line, std::shared_ptr<Line> previousLine) {
    const std::string& str = line->string();
    std::string trimmed = trimString(str);
    
    // Empty line
    if (trimmed.empty()) {
        return LineType::Empty;
    }
    
    // Check for forced elements first
    if (!str.empty()) {
        char firstChar = str[0];
        
        // Forced scene heading
        if (firstChar == '.' && str.length() > 1 && str[1] != '.') {
            // Extract scene number if present
            std::string sceneNum = patterns_.extractSceneNumber(str);
            if (!sceneNum.empty()) {
                line->setSceneNumber(sceneNum);
            }
            return LineType::Heading;
        }
        
        // Forced character
        if (firstChar == '@') {
            return LineType::Character;
        }
        
        // Forced transition
        if (firstChar == '>' && (str.length() < 2 || str.back() != '<')) {
            return LineType::Transition;
        }
        
        // Centered text
        if (firstChar == '>' && str.back() == '<') {
            return LineType::Centered;
        }
        
        // Lyrics
        if (firstChar == '~') {
            return LineType::Lyrics;
        }
        
        // Section
        if (firstChar == '#') {
            int depth = 0;
            if (patterns_.matchesSection(str, &depth)) {
                line->setSectionDepth(depth);
                return LineType::Section;
            }
        }
        
        // Synopsis
        if (firstChar == '=' && str.length() > 1 && str[1] != '=') {
            return LineType::Synopsis;
        }
        
        // Page break
        if (patterns_.matchesPageBreak(str)) {
            return LineType::PageBreak;
        }
    }
    
    // Title page elements (at beginning of document)
    if (firstTime_ && lines_.empty()) {
        if (patterns_.matchesTitlePageKey(str)) {
            std::string key = patterns_.extractTitlePageKey(str);
            if (key == "title") return LineType::TitlePageTitle;
            if (key == "author" || key == "authors") return LineType::TitlePageAuthor;
            if (key == "credit") return LineType::TitlePageCredit;
            if (key == "source") return LineType::TitlePageSource;
            if (key == "contact") return LineType::TitlePageContact;
            if (key == "draft date") return LineType::TitlePageDraftDate;
            return LineType::TitlePageUnknown;
        }
    }
    
    // Continue title page if previous was title page
    if (previousLine && isTitlePageType(previousLine->type())) {
        // Indented continuation
        if (!str.empty() && (str[0] == ' ' || str[0] == '\t')) {
            return previousLine->type();
        }
        // New title page key
        if (patterns_.matchesTitlePageKey(str)) {
            std::string key = patterns_.extractTitlePageKey(str);
            if (key == "title") return LineType::TitlePageTitle;
            if (key == "author" || key == "authors") return LineType::TitlePageAuthor;
            if (key == "credit") return LineType::TitlePageCredit;
            if (key == "source") return LineType::TitlePageSource;
            if (key == "contact") return LineType::TitlePageContact;
            if (key == "draft date") return LineType::TitlePageDraftDate;
            return LineType::TitlePageUnknown;
        }
    }
    
    // Scene heading (INT./EXT./etc.)
    if (patterns_.matchesSceneHeading(trimmed)) {
        std::string sceneNum = patterns_.extractSceneNumber(str);
        if (!sceneNum.empty()) {
            line->setSceneNumber(sceneNum);
        }
        return LineType::Heading;
    }
    
    // Shot (uppercase ending with :)
    if (patterns_.matchesShot(trimmed) && isUppercase(trimmed)) {
        return LineType::Shot;
    }
    
    // Character cue - must follow empty line
    bool prevEmpty = !previousLine || previousLine->type() == LineType::Empty;
    if (prevEmpty && patterns_.matchesCharacter(trimmed)) {
        // Check for dual dialogue marker
        if (patterns_.matchesDualDialogue(str)) {
            return LineType::DualDialogueCharacter;
        }
        return LineType::Character;
    }
    
    // Parenthetical - follows character or dialogue
    if (previousLine) {
        LineType prevType = previousLine->type();
        if ((prevType == LineType::Character || 
             prevType == LineType::Dialogue ||
             prevType == LineType::DualDialogueCharacter ||
             prevType == LineType::DualDialogue) &&
            patterns_.matchesParenthetical(str)) {
            
            if (prevType == LineType::DualDialogueCharacter || 
                prevType == LineType::DualDialogue ||
                prevType == LineType::DualDialogueParenthetical) {
                return LineType::DualDialogueParenthetical;
            }
            return LineType::Parenthetical;
        }
    }
    
    // Dialogue - follows character, parenthetical, or more dialogue
    if (previousLine) {
        LineType prevType = previousLine->type();
        if (prevType == LineType::Character || 
            prevType == LineType::Parenthetical ||
            prevType == LineType::Dialogue) {
            return LineType::Dialogue;
        }
        if (prevType == LineType::DualDialogueCharacter || 
            prevType == LineType::DualDialogueParenthetical ||
            prevType == LineType::DualDialogue) {
            return LineType::DualDialogue;
        }
    }
    
    // Transition
    if (prevEmpty && patterns_.matchesTransition(trimmed)) {
        return LineType::Transition;
    }
    
    // Default to action
    return LineType::Action;
}

void FountainParser::parseFormatting(std::shared_ptr<Line> line) {
    const std::string& str = line->string();
    if (str.empty()) return;
    
    // Reset formatting ranges
    line->boldRanges().clear();
    line->italicRanges().clear();
    line->underlinedRanges().clear();
    line->noteRanges().clear();
    line->omittedRanges().clear();
    
    // Parse bold **text**
    std::regex boldRegex("\\*\\*(.+?)\\*\\*");
    auto boldBegin = std::sregex_iterator(str.begin(), str.end(), boldRegex);
    auto boldEnd = std::sregex_iterator();
    for (auto it = boldBegin; it != boldEnd; ++it) {
        size_t start = it->position();
        size_t len = it->length();
        line->boldRanges().addRange(Range(start, len));
    }
    
    // Parse italic *text* (simplified - single asterisk not followed by asterisk)
    std::regex italicRegex("\\*([^*]+)\\*");
    auto italicBegin = std::sregex_iterator(str.begin(), str.end(), italicRegex);
    auto italicEnd = std::sregex_iterator();
    for (auto it = italicBegin; it != italicEnd; ++it) {
        size_t start = it->position();
        size_t len = it->length();
        // Don't add if overlaps with bold
        bool overlaps = false;
        for (size_t i = start; i < start + len; ++i) {
            if (line->boldRanges().contains(i)) {
                overlaps = true;
                break;
            }
        }
        if (!overlaps) {
            line->italicRanges().addRange(Range(start, len));
        }
    }
    
    // Parse underline _text_
    std::regex underlineRegex("_(.+?)_");
    auto underlineBegin = std::sregex_iterator(str.begin(), str.end(), underlineRegex);
    auto underlineEnd = std::sregex_iterator();
    for (auto it = underlineBegin; it != underlineEnd; ++it) {
        size_t start = it->position();
        size_t len = it->length();
        line->underlinedRanges().addRange(Range(start, len));
    }
}

void FountainParser::parseNotes(std::shared_ptr<Line> line) {
    const std::string& str = line->string();
    line->noteData().clear();
    line->noteRanges().clear();
    
    // Parse [[notes]]
    std::regex noteRegex("\\[\\[([^\\]]*?)\\]\\]");
    auto noteBegin = std::sregex_iterator(str.begin(), str.end(), noteRegex);
    auto noteEnd = std::sregex_iterator();
    
    for (auto it = noteBegin; it != noteEnd; ++it) {
        size_t start = it->position();
        size_t len = it->length();
        
        NoteData note;
        note.content = (*it)[1].str();
        note.range = Range(start, len);
        
        // Check for special note types
        std::string content = note.content;
        std::transform(content.begin(), content.end(), content.begin(), ::tolower);
        
        // Color note
        if (content.find("color") == 0) {
            size_t spacePos = note.content.find(' ');
            if (spacePos != std::string::npos) {
                line->setColor(note.content.substr(spacePos + 1));
            }
        }
        // Marker note
        else if (content.find("marker") == 0) {
            note.isMarker = true;
            size_t spacePos = note.content.find(' ');
            if (spacePos != std::string::npos) {
                std::string rest = note.content.substr(spacePos + 1);
                size_t colonPos = rest.find(':');
                if (colonPos != std::string::npos) {
                    line->setMarker(rest.substr(0, colonPos));
                    line->setMarkerDescription(rest.substr(colonPos + 1));
                } else {
                    line->setMarker(rest);
                }
                line->setMarkerRange(note.range);
            }
        }
        
        line->noteData().push_back(note);
        line->noteRanges().addRange(note.range);
    }
    
    // Parse /* omissions */
    std::regex omitRegex("/\\*([^*]|\\*[^/])*\\*/");
    auto omitBegin = std::sregex_iterator(str.begin(), str.end(), omitRegex);
    auto omitEnd = std::sregex_iterator();
    
    for (auto it = omitBegin; it != omitEnd; ++it) {
        size_t start = it->position();
        size_t len = it->length();
        line->omittedRanges().addRange(Range(start, len));
    }
    
    // Check for unclosed omission
    size_t omitOpen = str.rfind("/*");
    size_t omitClose = str.rfind("*/");
    if (omitOpen != std::string::npos) {
        if (omitClose == std::string::npos || omitClose < omitOpen) {
            line->setOmitOut(true);
        }
    }
    
    // Check for unclosed note
    size_t noteOpen = str.rfind("[[");
    size_t noteClose = str.rfind("]]");
    if (noteOpen != std::string::npos) {
        if (noteClose == std::string::npos || noteClose < noteOpen) {
            line->setNoteOut(true);
        }
    }
}

void FountainParser::parseTitlePage() {
    titlePage_.clear();
    hasTitlePage_ = false;
    
    if (lines_.empty()) return;
    
    // Check if first line is a title page key
    auto firstLine = lines_[0];
    if (!isTitlePageType(firstLine->type())) return;
    
    hasTitlePage_ = true;
    
    TitlePageEntry currentEntry;
    
    for (size_t i = 0; i < lines_.size(); ++i) {
        auto line = lines_[i];
        
        if (!isTitlePageType(line->type())) {
            // End of title page
            if (!currentEntry.key.empty()) {
                titlePage_.push_back(currentEntry);
            }
            break;
        }
        
        if (line->type() == LineType::Empty) {
            // End of title page
            if (!currentEntry.key.empty()) {
                titlePage_.push_back(currentEntry);
            }
            break;
        }
        
        // Check if this is a new key
        std::string key = patterns_.extractTitlePageKey(line->string());
        if (!key.empty()) {
            // Save previous entry
            if (!currentEntry.key.empty()) {
                titlePage_.push_back(currentEntry);
            }
            currentEntry = TitlePageEntry();
            currentEntry.key = key;
            currentEntry.lines.push_back(line);
        } else {
            // Continuation of current entry
            currentEntry.lines.push_back(line);
        }
    }
    
    if (!currentEntry.key.empty()) {
        titlePage_.push_back(currentEntry);
    }
}

void FountainParser::updateOutline() {
    outline_.clear();
    
    std::shared_ptr<OutlineScene> currentScene = nullptr;
    std::vector<OutlineScene*> sectionStack;
    
    for (size_t i = 0; i < lines_.size(); ++i) {
        auto line = lines_[i];
        
        // Close current scene at next heading/section
        if (line->type() == LineType::Heading || line->type() == LineType::Section) {
            if (currentScene) {
                // Calculate length
                currentScene->setLength(line->position() - currentScene->position());
            }
            
            auto scene = OutlineScene::create(line);
            
            if (line->type() == LineType::Section) {
                size_t depth = line->sectionDepth();
                
                // Pop sections from stack until we find parent
                while (!sectionStack.empty() && 
                       sectionStack.back()->sectionDepth() >= depth) {
                    sectionStack.pop_back();
                }
                
                if (!sectionStack.empty()) {
                    scene->setParent(sectionStack.back());
                    sectionStack.back()->children().push_back(scene);
                } else {
                    outline_.push_back(scene);
                }
                
                sectionStack.push_back(scene.get());
            } else {
                // Scene heading
                if (!sectionStack.empty()) {
                    scene->setParent(sectionStack.back());
                    sectionStack.back()->children().push_back(scene);
                } else {
                    outline_.push_back(scene);
                }
            }
            
            currentScene = scene;
        }
        else if (line->type() == LineType::Synopsis && currentScene) {
            currentScene->synopsis().push_back(line);
        }
        else if (currentScene) {
            // Add line to current scene
            currentScene->lines().push_back(line);
            
            // Track characters
            if (line->type() == LineType::Character || 
                line->type() == LineType::DualDialogueCharacter) {
                std::string name = line->characterName();
                if (!name.empty()) {
                    auto& chars = currentScene->characters();
                    if (std::find(chars.begin(), chars.end(), name) == chars.end()) {
                        chars.push_back(name);
                    }
                }
            }
        }
    }
    
    // Close final scene
    if (currentScene && !lines_.empty()) {
        auto lastLine = lines_.back();
        currentScene->setLength(lastLine->position() + lastLine->length() - currentScene->position());
    }
    
    outlineChanges_.needsFullUpdate = true;
}

void FountainParser::updateSceneNumbers() {
    int sceneNumber = 1;
    
    for (auto& scene : outline_) {
        if (scene->type() == LineType::Heading) {
            if (scene->sceneNumber().empty()) {
                scene->setSceneNumber(std::to_string(sceneNumber));
                sceneNumber++;
            } else {
                // Try to parse existing scene number
                // If it's numeric, update counter
                try {
                    int num = std::stoi(scene->sceneNumber());
                    if (num >= sceneNumber) {
                        sceneNumber = num + 1;
                    }
                } catch (...) {
                    // Non-numeric scene number, just increment
                    sceneNumber++;
                }
            }
        }
        
        // Recurse into children
        std::function<void(std::vector<std::shared_ptr<OutlineScene>>&)> updateChildren;
        updateChildren = [&](std::vector<std::shared_ptr<OutlineScene>>& children) {
            for (auto& child : children) {
                if (child->type() == LineType::Heading) {
                    if (child->sceneNumber().empty()) {
                        child->setSceneNumber(std::to_string(sceneNumber));
                        sceneNumber++;
                    }
                }
                updateChildren(child->children());
            }
        };
        updateChildren(scene->children());
    }
}

void FountainParser::parseChangeInRange(const Range& range, const std::string& replacementString) {
    // For now, just reparse everything
    // A more efficient implementation would only update affected lines
    std::string text = rawText();
    
    std::string newText;
    if (range.location > 0) {
        newText = text.substr(0, range.location);
    }
    newText += replacementString;
    if (range.end() < text.length()) {
        newText += text.substr(range.end());
    }
    
    parseText(newText);
}

void FountainParser::resetParsing() {
    std::string text = rawText();
    parseText(text);
}

std::string FountainParser::rawText() const {
    std::string result;
    for (size_t i = 0; i < lines_.size(); ++i) {
        result += lines_[i]->string();
        if (i < lines_.size() - 1) {
            result += '\n';
        }
    }
    return result;
}

std::string FountainParser::screenplayForSaving() const {
    return rawText();
}

std::shared_ptr<Line> FountainParser::lineAtIndex(size_t index) const {
    if (index < lines_.size()) {
        return lines_[index];
    }
    return nullptr;
}

std::shared_ptr<Line> FountainParser::lineAtPosition(size_t position) const {
    for (const auto& line : lines_) {
        if (position >= line->position() && position < line->position() + line->length() + 1) {
            return line;
        }
    }
    return nullptr;
}

size_t FountainParser::indexOfLine(std::shared_ptr<Line> line) const {
    for (size_t i = 0; i < lines_.size(); ++i) {
        if (lines_[i] == line || lines_[i]->uuid() == line->uuid()) {
            return i;
        }
    }
    return std::string::npos;
}

std::vector<std::shared_ptr<Line>> FountainParser::safeLines() const {
    return lines_;
}

std::vector<std::shared_ptr<OutlineScene>> FountainParser::safeOutline() const {
    return outline_;
}

std::vector<std::shared_ptr<OutlineScene>> FountainParser::scenes() const {
    std::vector<std::shared_ptr<OutlineScene>> result;
    
    std::function<void(const std::vector<std::shared_ptr<OutlineScene>>&)> collectScenes;
    collectScenes = [&](const std::vector<std::shared_ptr<OutlineScene>>& items) {
        for (const auto& item : items) {
            if (item->type() == LineType::Heading) {
                result.push_back(item);
            }
            collectScenes(item->children());
        }
    };
    
    collectScenes(outline_);
    return result;
}

size_t FountainParser::numberOfScenes() const {
    return scenes().size();
}

std::vector<std::shared_ptr<Line>> FountainParser::titlePageLines() const {
    std::vector<std::shared_ptr<Line>> result;
    for (const auto& entry : titlePage_) {
        for (const auto& line : entry.lines) {
            result.push_back(line);
        }
    }
    return result;
}

std::string FountainParser::titlePageAsString() const {
    std::string result;
    for (const auto& line : titlePageLines()) {
        result += line->string() + "\n";
    }
    return result;
}

std::vector<std::string> FountainParser::characterNames() const {
    std::map<std::string, int> counts;
    
    for (const auto& line : lines_) {
        if (line->type() == LineType::Character || 
            line->type() == LineType::DualDialogueCharacter) {
            std::string name = line->characterName();
            if (!name.empty()) {
                counts[name]++;
            }
        }
    }
    
    std::vector<std::string> result;
    for (const auto& pair : counts) {
        result.push_back(pair.first);
    }
    
    // Sort by frequency
    std::sort(result.begin(), result.end(), [&counts](const std::string& a, const std::string& b) {
        return counts.at(a) > counts.at(b);
    });
    
    return result;
}

std::vector<std::string> FountainParser::sceneHeadings() const {
    std::vector<std::string> result;
    
    for (const auto& line : lines_) {
        if (line->type() == LineType::Heading) {
            std::string heading = line->stringForDisplay();
            if (!heading.empty()) {
                result.push_back(heading);
            }
        }
    }
    
    return result;
}

bool FountainParser::isUppercase(const std::string& str) const {
    for (char c : str) {
        if (std::isalpha(static_cast<unsigned char>(c)) && 
            !std::isupper(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    return true;
}

bool FountainParser::isEmpty(const std::string& str) const {
    for (char c : str) {
        if (!std::isspace(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    return true;
}

std::string FountainParser::trimString(const std::string& str) const {
    size_t start = str.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = str.find_last_not_of(" \t\r\n");
    return str.substr(start, end - start + 1);
}

std::vector<std::string> FountainParser::splitIntoLines(const std::string& text) const {
    std::vector<std::string> result;
    std::string line;
    
    for (size_t i = 0; i < text.size(); ++i) {
        char c = text[i];
        
        if (c == '\r') {
            // Handle \r\n or standalone \r
            result.push_back(line);
            line.clear();
            if (i + 1 < text.size() && text[i + 1] == '\n') {
                ++i; // Skip \n
            }
        } else if (c == '\n') {
            result.push_back(line);
            line.clear();
        } else {
            line += c;
        }
    }
    
    // Don't forget last line
    if (!line.empty() || (!text.empty() && (text.back() == '\n' || text.back() == '\r'))) {
        result.push_back(line);
    }
    
    return result;
}

bool FountainParser::isDialogueElement(LineType type) const {
    return type == LineType::Character ||
           type == LineType::Parenthetical ||
           type == LineType::Dialogue ||
           type == LineType::DualDialogueCharacter ||
           type == LineType::DualDialogueParenthetical ||
           type == LineType::DualDialogue;
}

bool FountainParser::isPreviousLineDialogueRelated(std::shared_ptr<Line> prevLine) const {
    if (!prevLine) return false;
    return isDialogueElement(prevLine->type());
}

} // namespace Beat
