#pragma once

#include <string>
#include <map>

namespace Beat {

/// Document settings stored in Fountain file
class DocumentSettings {
public:
    DocumentSettings() = default;
    
    // Scene numbering
    bool sceneNumberingEnabled() const { return sceneNumbering_; }
    void setSceneNumberingEnabled(bool val) { sceneNumbering_ = val; }
    
    int sceneNumberStart() const { return sceneNumberStart_; }
    void setSceneNumberStart(int start) { sceneNumberStart_ = start; }
    
    // Revision tracking
    int revisionLevel() const { return revisionLevel_; }
    void setRevisionLevel(int level) { revisionLevel_ = level; }
    
    // Page size
    enum class PageSize { USLetter, A4 };
    PageSize pageSize() const { return pageSize_; }
    void setPageSize(PageSize size) { pageSize_ = size; }
    
    // Custom data
    void set(const std::string& key, const std::string& value);
    std::string get(const std::string& key) const;
    bool has(const std::string& key) const;
    
    // Serialization
    std::string serialize() const;
    void deserialize(const std::string& json);
    
private:
    bool sceneNumbering_ = true;
    int sceneNumberStart_ = 1;
    int revisionLevel_ = 0;
    PageSize pageSize_ = PageSize::USLetter;
    
    std::map<std::string, std::string> customData_;
};

} // namespace Beat
