#pragma once

#include "parser/Line.h"
#include <string>
#include <vector>
#include <memory>
#include <set>

namespace Beat {

/// Forward declarations
class FountainParser;

/// OutlineScene - represents a scene or section in the document outline
/// Ported from Beat's OutlineScene.h/OutlineScene.m
class OutlineScene {
public:
    OutlineScene() = default;
    explicit OutlineScene(std::shared_ptr<Line> headingLine);
    
    static std::shared_ptr<OutlineScene> create(std::shared_ptr<Line> line);
    
    // The heading line of this scene
    std::shared_ptr<Line> line() const { return line_; }
    void setLine(std::shared_ptr<Line> l) { line_ = l; }
    
    // Line type (forwarded from heading)
    LineType type() const;
    
    // Scene information
    std::string string() const;
    std::string stringForDisplay() const;
    
    std::string sceneNumber() const;
    void setSceneNumber(const std::string& num);
    
    std::string color() const;
    
    // Hierarchy
    OutlineScene* parent() const { return parent_; }
    void setParent(OutlineScene* p) { parent_ = p; }
    
    std::vector<std::shared_ptr<OutlineScene>>& children() { return children_; }
    const std::vector<std::shared_ptr<OutlineScene>>& children() const { return children_; }
    
    std::vector<OutlineScene*> siblings() const;
    
    size_t sectionDepth() const;
    void setSectionDepth(size_t depth);
    
    // Position and length
    size_t position() const;
    size_t length() const { return length_; }
    void setLength(size_t len) { length_ = len; }
    
    // Convenience accessors (same as position/length)
    size_t sceneStart() const { return position(); }
    size_t sceneLength() const { return length_; }
    
    // Lines in this scene
    std::vector<std::shared_ptr<Line>>& lines() { return lines_; }
    const std::vector<std::shared_ptr<Line>>& lines() const { return lines_; }
    
    // Synopsis lines
    std::vector<std::shared_ptr<Line>>& synopsis() { return synopsis_; }
    const std::vector<std::shared_ptr<Line>>& synopsis() const { return synopsis_; }
    
    // Notes in this scene
    std::vector<NoteData>& notes() { return notes_; }
    const std::vector<NoteData>& notes() const { return notes_; }
    
    // Storybeats
    std::vector<Storybeat>& beats() { return beats_; }
    const std::vector<Storybeat>& beats() const { return beats_; }
    
    // Storylines (names)
    std::vector<std::string>& storylines() { return storylines_; }
    const std::vector<std::string>& storylines() const { return storylines_; }
    
    // Characters with dialogue in this scene
    std::vector<std::string>& characters() { return characters_; }
    const std::vector<std::string>& characters() const { return characters_; }
    
    // Markers
    std::set<std::string>& markerColors() { return markerColors_; }
    const std::set<std::string>& markerColors() const { return markerColors_; }
    
    std::vector<std::pair<std::string, std::string>>& markers() { return markers_; }
    const std::vector<std::pair<std::string, std::string>>& markers() const { return markers_; }
    
    // Omission
    bool omitted() const { return omitted_; }
    void setOmitted(bool val) { omitted_ = val; }
    
    size_t omissionStartsAt() const { return omissionStartsAt_; }
    void setOmissionStartsAt(size_t pos) { omissionStartsAt_ = pos; }
    
    size_t omissionEndsAt() const { return omissionEndsAt_; }
    void setOmissionEndsAt(size_t pos) { omissionEndsAt_ = pos; }
    
    // Estimated time length in eighths of a page (1 page = 1 minute)
    int timeLength() const;
    
    // Type as string (for serialization)
    std::string typeAsString() const;
    
private:
    std::shared_ptr<Line> line_;
    OutlineScene* parent_ = nullptr;
    std::vector<std::shared_ptr<OutlineScene>> children_;
    
    size_t length_ = 0;
    
    std::vector<std::shared_ptr<Line>> lines_;
    std::vector<std::shared_ptr<Line>> synopsis_;
    std::vector<NoteData> notes_;
    std::vector<Storybeat> beats_;
    std::vector<std::string> storylines_;
    std::vector<std::string> characters_;
    
    std::set<std::string> markerColors_;
    std::vector<std::pair<std::string, std::string>> markers_; // color, description
    
    bool omitted_ = false;
    size_t omissionStartsAt_ = 0;
    size_t omissionEndsAt_ = 0;
};

/// Changes to the outline (for incremental updates)
struct OutlineChanges {
    std::vector<std::shared_ptr<OutlineScene>> added;
    std::vector<std::shared_ptr<OutlineScene>> removed;
    std::vector<std::shared_ptr<OutlineScene>> updated;
    bool needsFullUpdate = false;
    
    bool hasChanges() const {
        return !added.empty() || !removed.empty() || !updated.empty() || needsFullUpdate;
    }
    
    void clear() {
        added.clear();
        removed.clear();
        updated.clear();
        needsFullUpdate = false;
    }
};

} // namespace Beat
