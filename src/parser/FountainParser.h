#pragma once

#include "parser/Line.h"
#include "parser/OutlineScene.h"
#include "parser/FountainRegexes.h"
#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <map>

namespace Beat {

/// Title page entry
struct TitlePageEntry {
    std::string key;
    std::vector<std::shared_ptr<Line>> lines;
};

/// Parser delegate interface
class FountainParserDelegate {
public:
    virtual ~FountainParserDelegate() = default;
    
    /// Called when lines need reformatting
    virtual void reformatLinesAtIndices(const std::vector<size_t>& indices) {}
    
    /// Called when outline changes
    virtual void outlineDidUpdate(const OutlineChanges& changes) {}
    
    /// Called when a line was removed
    virtual void lineWasRemoved(std::shared_ptr<Line> line) {}
};

/// Continuous Fountain Parser
/// Ported from Beat's ContinuousFountainParser.h/m
/// Parses Fountain screenplay format incrementally
class FountainParser {
public:
    FountainParser();
    explicit FountainParser(const std::string& text);
    FountainParser(const std::string& text, FountainParserDelegate* delegate);
    
    /// Set delegate for parser events
    void setDelegate(FountainParserDelegate* delegate) { delegate_ = delegate; }
    
    /// Parse the full text (replaces current content)
    void parseText(const std::string& text);
    
    /// Parse an incremental change
    void parseChangeInRange(const Range& range, const std::string& replacementString);
    
    /// Reparse the whole document
    void resetParsing();
    
    /// Get the raw text of the document
    std::string rawText() const;
    
    /// Get text formatted for saving (with any preprocessing)
    std::string screenplayForSaving() const;
    
    // Line access
    const std::vector<std::shared_ptr<Line>>& lines() const { return lines_; }
    std::vector<std::shared_ptr<Line>>& lines() { return lines_; }
    
    size_t lineCount() const { return lines_.size(); }
    
    std::shared_ptr<Line> lineAtIndex(size_t index) const;
    std::shared_ptr<Line> lineAtPosition(size_t position) const;
    size_t indexOfLine(std::shared_ptr<Line> line) const;
    
    /// Get lines in a safe way (copy for thread safety)
    std::vector<std::shared_ptr<Line>> safeLines() const;
    
    // Outline access
    const std::vector<std::shared_ptr<OutlineScene>>& outline() const { return outline_; }
    std::vector<std::shared_ptr<OutlineScene>> safeOutline() const;
    
    /// Get only scenes (not sections)
    std::vector<std::shared_ptr<OutlineScene>> scenes() const;
    
    size_t numberOfScenes() const;
    
    // Title page
    bool hasTitlePage() const { return hasTitlePage_; }
    const std::vector<TitlePageEntry>& titlePage() const { return titlePage_; }
    std::vector<std::shared_ptr<Line>> titlePageLines() const;
    std::string titlePageAsString() const;
    
    // Changed indices (for formatting updates)
    const std::vector<size_t>& changedIndices() const { return changedIndices_; }
    void clearChangedIndices() { changedIndices_.clear(); }
    
    // Outline changes
    const OutlineChanges& outlineChanges() const { return outlineChanges_; }
    void clearOutlineChanges() { outlineChanges_.clear(); }
    
    // Character names in document
    std::vector<std::string> characterNames() const;
    
    // Scene headings in document
    std::vector<std::string> sceneHeadings() const;
    
private:
    // Parsing methods
    void parseTextInternal(const std::string& text);
    void parseLine(std::shared_ptr<Line> line, std::shared_ptr<Line> previousLine);
    LineType parseLineType(std::shared_ptr<Line> line, std::shared_ptr<Line> previousLine);
    
    void updateOutline();
    void updateSceneNumbers();
    void parseTitlePage();
    void parseFormatting(std::shared_ptr<Line> line);
    void parseNotes(std::shared_ptr<Line> line);
    
    // Line manipulation
    void addLine(std::shared_ptr<Line> line, size_t index);
    void removeLine(size_t index);
    void replaceLine(size_t index, std::shared_ptr<Line> newLine);
    
    // Helper methods
    bool isUppercase(const std::string& str) const;
    bool isEmpty(const std::string& str) const;
    std::string trimString(const std::string& str) const;
    std::vector<std::string> splitIntoLines(const std::string& text) const;
    
    // Dialogue tracking
    bool isDialogueElement(LineType type) const;
    bool isPreviousLineDialogueRelated(std::shared_ptr<Line> prevLine) const;
    
private:
    std::vector<std::shared_ptr<Line>> lines_;
    std::vector<std::shared_ptr<OutlineScene>> outline_;
    std::vector<TitlePageEntry> titlePage_;
    
    bool hasTitlePage_ = false;
    bool firstTime_ = true;
    
    std::vector<size_t> changedIndices_;
    OutlineChanges outlineChanges_;
    
    FountainParserDelegate* delegate_ = nullptr;
    
    // Caches
    std::map<std::string, int> characterCounts_;
    std::vector<std::string> sceneHeadingCache_;
    
    // Regex patterns
    const FountainRegex::Patterns& patterns_;
};

} // namespace Beat
