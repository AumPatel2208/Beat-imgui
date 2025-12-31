#pragma once

#include "parser/LineType.h"
#include <string>
#include <vector>
#include <set>
#include <map>
#include <memory>
#include <optional>

namespace Beat {

/// Forward declarations
class OutlineScene;
class FountainParser;

/// Range structure for text ranges
struct Range {
    size_t location = 0;
    size_t length = 0;
    
    Range() = default;
    Range(size_t loc, size_t len) : location(loc), length(len) {}
    
    size_t end() const { return location + length; }
    bool empty() const { return length == 0; }
    bool contains(size_t pos) const { return pos >= location && pos < end(); }
    bool intersects(const Range& other) const {
        return location < other.end() && other.location < end();
    }
};

/// Index set for storing ranges (simplified version)
class IndexSet {
public:
    void add(size_t index);
    void addRange(const Range& range);
    void remove(size_t index);
    void removeRange(const Range& range);
    void clear();
    
    bool contains(size_t index) const;
    bool empty() const { return indices_.empty(); }
    size_t count() const { return indices_.size(); }
    
    const std::set<size_t>& indices() const { return indices_; }
    
    // Get ranges as contiguous groups
    std::vector<Range> ranges() const;
    
private:
    std::set<size_t> indices_;
};

/// Note data structure
struct NoteData {
    std::string content;
    Range range;
    std::string color;
    bool isMarker = false;
};

/// Storybeat data
struct Storybeat {
    std::string storyline;
    std::string beat;
    Range range;
};

/// Line class - represents a single line in the Fountain document
/// Ported from Beat's Line.h/Line.m
class Line {
public:
    // Constructors
    Line() = default;
    Line(const std::string& str, LineType type = LineType::Action);
    Line(const std::string& str, size_t position);
    Line(const std::string& str, LineType type, size_t position);
    
    // Copy
    std::shared_ptr<Line> clone() const;
    
    // Basic properties
    LineType type() const { return type_; }
    void setType(LineType type) { type_ = type; }
    
    const std::string& string() const { return string_; }
    void setString(const std::string& str);
    
    size_t position() const { return position_; }
    void setPosition(size_t pos) { position_ = pos; }
    
    size_t length() const { return string_.length(); }
    
    // Range including line break
    Range range() const { return Range(position_, length() + 1); }
    // Range excluding line break
    Range textRange() const { return Range(position_, length()); }
    
    // Scene information
    const std::string& sceneNumber() const { return sceneNumber_; }
    void setSceneNumber(const std::string& num) { sceneNumber_ = num; }
    
    const std::string& color() const { return color_; }
    void setColor(const std::string& col) { color_ = col; }
    
    size_t sectionDepth() const { return sectionDepth_; }
    void setSectionDepth(size_t depth) { sectionDepth_ = depth; }
    
    // String manipulation
    std::string stripFormatting() const;
    std::string stripSceneNumber() const;
    std::string stripNotes() const;
    std::string stringForDisplay() const;
    std::string trimmed() const;
    std::string characterName() const;
    
    // Title page
    std::string titlePageKey() const;
    std::string titlePageValue() const;
    
    // Formatting ranges
    IndexSet& boldRanges() { return boldRanges_; }
    IndexSet& italicRanges() { return italicRanges_; }
    IndexSet& underlinedRanges() { return underlinedRanges_; }
    IndexSet& noteRanges() { return noteRanges_; }
    IndexSet& omittedRanges() { return omittedRanges_; }
    IndexSet& highlightRanges() { return highlightRanges_; }
    IndexSet& strikeoutRanges() { return strikeoutRanges_; }
    IndexSet& macroRanges() { return macroRanges_; }
    
    const IndexSet& boldRanges() const { return boldRanges_; }
    const IndexSet& italicRanges() const { return italicRanges_; }
    const IndexSet& underlinedRanges() const { return underlinedRanges_; }
    const IndexSet& noteRanges() const { return noteRanges_; }
    const IndexSet& omittedRanges() const { return omittedRanges_; }
    const IndexSet& highlightRanges() const { return highlightRanges_; }
    const IndexSet& strikeoutRanges() const { return strikeoutRanges_; }
    const IndexSet& macroRanges() const { return macroRanges_; }
    
    // Reset and recalculate formatting
    void resetFormatting();
    bool noFormatting() const;
    
    // Omissions
    bool omitIn() const { return omitIn_; }
    void setOmitIn(bool val) { omitIn_ = val; }
    bool omitOut() const { return omitOut_; }
    void setOmitOut(bool val) { omitOut_ = val; }
    bool opensOrClosesOmission() const { return omitIn_ || omitOut_; }
    
    // Notes
    bool noteIn() const { return noteIn_; }
    void setNoteIn(bool val) { noteIn_ = val; }
    bool noteOut() const { return noteOut_; }
    void setNoteOut(bool val) { noteOut_ = val; }
    
    const std::vector<NoteData>& noteData() const { return noteData_; }
    std::vector<NoteData>& noteData() { return noteData_; }
    
    // Markers
    const std::string& marker() const { return marker_; }
    void setMarker(const std::string& m) { marker_ = m; }
    const std::string& markerDescription() const { return markerDescription_; }
    void setMarkerDescription(const std::string& desc) { markerDescription_ = desc; }
    Range markerRange() const { return markerRange_; }
    void setMarkerRange(const Range& r) { markerRange_ = r; }
    
    // Storybeats
    const std::vector<Storybeat>& beats() const { return beats_; }
    std::vector<Storybeat>& beats() { return beats_; }
    
    // Revisions
    std::map<int, IndexSet>& revisedRanges() { return revisedRanges_; }
    const std::map<int, IndexSet>& revisedRanges() const { return revisedRanges_; }
    int revisionGeneration() const { return revisionGeneration_; }
    void setRevisionGeneration(int gen) { revisionGeneration_ = gen; }
    
    // Convenience
    bool effectivelyEmpty() const;
    bool visibleContentIsUppercase() const;
    char lastCharacter() const;
    
    // Forced elements
    bool forcedCharacterCue() const { return forcedCharacterCue_; }
    void setForcedCharacterCue(bool val) { forcedCharacterCue_ = val; }
    
    // Collapsing (for sections)
    bool collapsed() const { return collapsed_; }
    void setCollapsed(bool val) { collapsed_ = val; }
    
    // Unique identifier
    uint64_t uuid() const { return uuid_; }
    void setUuid(uint64_t id) { uuid_ = id; }
    
    // Pagination helpers
    bool nextElementIsDualDialogue() const { return nextElementIsDualDialogue_; }
    void setNextElementIsDualDialogue(bool val) { nextElementIsDualDialogue_ = val; }
    bool beginsNewParagraph() const { return beginsNewParagraph_; }
    void setBeginsNewParagraph(bool val) { beginsNewParagraph_ = val; }
    
private:
    static uint64_t nextUuid();
    
    LineType type_ = LineType::Empty;
    std::string string_;
    std::string originalString_;
    size_t position_ = 0;
    
    std::string sceneNumber_;
    std::string color_;
    size_t sectionDepth_ = 0;
    
    // Formatting
    IndexSet boldRanges_;
    IndexSet italicRanges_;
    IndexSet underlinedRanges_;
    IndexSet noteRanges_;
    IndexSet omittedRanges_;
    IndexSet highlightRanges_;
    IndexSet strikeoutRanges_;
    IndexSet macroRanges_;
    
    // Omissions
    bool omitIn_ = false;
    bool omitOut_ = false;
    
    // Notes
    bool noteIn_ = false;
    bool noteOut_ = false;
    std::vector<NoteData> noteData_;
    
    // Markers
    std::string marker_;
    std::string markerDescription_;
    Range markerRange_;
    
    // Storybeats
    std::vector<Storybeat> beats_;
    
    // Revisions
    std::map<int, IndexSet> revisedRanges_;
    int revisionGeneration_ = 0;
    
    // Flags
    bool forcedCharacterCue_ = false;
    bool collapsed_ = false;
    bool nextElementIsDualDialogue_ = false;
    bool beginsNewParagraph_ = true;
    
    // Identity
    uint64_t uuid_ = 0;
};

} // namespace Beat
