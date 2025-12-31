#include "parser/Line.h"
#include <algorithm>
#include <cctype>
#include <atomic>
#include <sstream>

namespace Beat {

// IndexSet implementation
void IndexSet::add(size_t index) {
    indices_.insert(index);
}

void IndexSet::addRange(const Range& range) {
    for (size_t i = range.location; i < range.end(); ++i) {
        indices_.insert(i);
    }
}

void IndexSet::remove(size_t index) {
    indices_.erase(index);
}

void IndexSet::removeRange(const Range& range) {
    for (size_t i = range.location; i < range.end(); ++i) {
        indices_.erase(i);
    }
}

void IndexSet::clear() {
    indices_.clear();
}

bool IndexSet::contains(size_t index) const {
    return indices_.find(index) != indices_.end();
}

std::vector<Range> IndexSet::ranges() const {
    std::vector<Range> result;
    if (indices_.empty()) return result;
    
    auto it = indices_.begin();
    size_t start = *it;
    size_t prev = *it;
    ++it;
    
    while (it != indices_.end()) {
        if (*it != prev + 1) {
            result.emplace_back(start, prev - start + 1);
            start = *it;
        }
        prev = *it;
        ++it;
    }
    result.emplace_back(start, prev - start + 1);
    
    return result;
}

// Line implementation
static std::atomic<uint64_t> s_uuidCounter{1};

uint64_t Line::nextUuid() {
    return s_uuidCounter.fetch_add(1);
}

Line::Line(const std::string& str, LineType type)
    : type_(type), string_(str), originalString_(str), uuid_(nextUuid()) {
}

Line::Line(const std::string& str, size_t position)
    : string_(str), originalString_(str), position_(position), uuid_(nextUuid()) {
}

Line::Line(const std::string& str, LineType type, size_t position)
    : type_(type), string_(str), originalString_(str), position_(position), uuid_(nextUuid()) {
}

void Line::setString(const std::string& str) {
    string_ = str;
}

std::shared_ptr<Line> Line::clone() const {
    auto copy = std::make_shared<Line>();
    copy->type_ = type_;
    copy->string_ = string_;
    copy->originalString_ = originalString_;
    copy->position_ = position_;
    copy->sceneNumber_ = sceneNumber_;
    copy->color_ = color_;
    copy->sectionDepth_ = sectionDepth_;
    copy->boldRanges_ = boldRanges_;
    copy->italicRanges_ = italicRanges_;
    copy->underlinedRanges_ = underlinedRanges_;
    copy->noteRanges_ = noteRanges_;
    copy->omittedRanges_ = omittedRanges_;
    copy->highlightRanges_ = highlightRanges_;
    copy->strikeoutRanges_ = strikeoutRanges_;
    copy->macroRanges_ = macroRanges_;
    copy->omitIn_ = omitIn_;
    copy->omitOut_ = omitOut_;
    copy->noteIn_ = noteIn_;
    copy->noteOut_ = noteOut_;
    copy->noteData_ = noteData_;
    copy->marker_ = marker_;
    copy->markerDescription_ = markerDescription_;
    copy->markerRange_ = markerRange_;
    copy->beats_ = beats_;
    copy->revisedRanges_ = revisedRanges_;
    copy->revisionGeneration_ = revisionGeneration_;
    copy->forcedCharacterCue_ = forcedCharacterCue_;
    copy->collapsed_ = collapsed_;
    copy->uuid_ = uuid_; // Keep same UUID for clones
    return copy;
}

std::string Line::trimmed() const {
    size_t start = string_.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = string_.find_last_not_of(" \t\r\n");
    return string_.substr(start, end - start + 1);
}

std::string Line::stripFormatting() const {
    std::string result;
    result.reserve(string_.size());
    
    for (size_t i = 0; i < string_.size(); ++i) {
        // Skip if in omitted range
        if (omittedRanges_.contains(i)) continue;
        // Skip if in note range
        if (noteRanges_.contains(i)) continue;
        
        char c = string_[i];
        // Skip formatting characters (simplified)
        if (c == '*' || c == '_') {
            // Check for bold/italic markers
            if (i + 1 < string_.size() && string_[i + 1] == c) {
                ++i; // Skip double marker
                continue;
            }
            continue;
        }
        result += c;
    }
    
    return result;
}

std::string Line::stripSceneNumber() const {
    if (sceneNumber_.empty()) return string_;
    
    // Find and remove #number# pattern
    size_t hashStart = string_.rfind('#');
    if (hashStart == std::string::npos) return string_;
    
    size_t hashEnd = string_.find('#', hashStart + 1);
    if (hashEnd == std::string::npos) return string_;
    
    std::string result = string_.substr(0, hashStart);
    if (hashEnd + 1 < string_.size()) {
        result += string_.substr(hashEnd + 1);
    }
    
    // Trim trailing whitespace
    size_t end = result.find_last_not_of(" \t");
    if (end != std::string::npos) {
        result = result.substr(0, end + 1);
    }
    
    return result;
}

std::string Line::stripNotes() const {
    std::string result;
    result.reserve(string_.size());
    
    bool inNote = false;
    for (size_t i = 0; i < string_.size(); ++i) {
        // Check for note open [[
        if (i + 1 < string_.size() && string_[i] == '[' && string_[i + 1] == '[') {
            inNote = true;
            ++i;
            continue;
        }
        // Check for note close ]]
        if (i + 1 < string_.size() && string_[i] == ']' && string_[i + 1] == ']') {
            inNote = false;
            ++i;
            continue;
        }
        if (!inNote) {
            result += string_[i];
        }
    }
    
    return result;
}

std::string Line::stringForDisplay() const {
    std::string result = stripFormatting();
    // Remove leading formatting character for forced types
    if (!result.empty()) {
        char first = result[0];
        if (first == '.' || first == '!' || first == '@' || first == '~' || first == '>') {
            result = result.substr(1);
        }
    }
    return result;
}

std::string Line::characterName() const {
    if (type_ != LineType::Character && type_ != LineType::DualDialogueCharacter) {
        return "";
    }
    
    std::string name = trimmed();
    
    // Remove @ if forced
    if (!name.empty() && name[0] == '@') {
        name = name.substr(1);
    }
    
    // Remove parenthetical extension
    size_t parenPos = name.find('(');
    if (parenPos != std::string::npos) {
        name = name.substr(0, parenPos);
    }
    
    // Remove ^ for dual dialogue
    if (!name.empty() && name.back() == '^') {
        name.pop_back();
    }
    
    // Trim again
    size_t end = name.find_last_not_of(" \t");
    if (end != std::string::npos) {
        name = name.substr(0, end + 1);
    }
    
    return name;
}

std::string Line::titlePageKey() const {
    size_t colonPos = string_.find(':');
    if (colonPos == std::string::npos) return "";
    
    std::string key = string_.substr(0, colonPos);
    // Convert to lowercase
    std::transform(key.begin(), key.end(), key.begin(), ::tolower);
    // Trim
    size_t start = key.find_first_not_of(" \t");
    size_t end = key.find_last_not_of(" \t");
    if (start == std::string::npos) return "";
    return key.substr(start, end - start + 1);
}

std::string Line::titlePageValue() const {
    size_t colonPos = string_.find(':');
    if (colonPos == std::string::npos) return "";
    if (colonPos + 1 >= string_.size()) return "";
    
    std::string value = string_.substr(colonPos + 1);
    // Trim
    size_t start = value.find_first_not_of(" \t");
    size_t end = value.find_last_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    return value.substr(start, end - start + 1);
}

void Line::resetFormatting() {
    boldRanges_.clear();
    italicRanges_.clear();
    underlinedRanges_.clear();
    noteRanges_.clear();
    omittedRanges_.clear();
    highlightRanges_.clear();
    strikeoutRanges_.clear();
    macroRanges_.clear();
    noteData_.clear();
    
    // TODO: Parse formatting from string
    // This would involve parsing *, **, _, [[]], /**/ etc.
}

bool Line::noFormatting() const {
    return boldRanges_.empty() && 
           italicRanges_.empty() && 
           underlinedRanges_.empty() &&
           highlightRanges_.empty() &&
           strikeoutRanges_.empty();
}

bool Line::effectivelyEmpty() const {
    if (string_.empty()) return true;
    
    // Check if only whitespace
    for (char c : string_) {
        if (!std::isspace(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    return true;
}

bool Line::visibleContentIsUppercase() const {
    std::string visible = stripFormatting();
    for (char c : visible) {
        if (std::isalpha(static_cast<unsigned char>(c)) && 
            !std::isupper(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    return true;
}

char Line::lastCharacter() const {
    if (string_.empty()) return '\0';
    return string_.back();
}

} // namespace Beat
