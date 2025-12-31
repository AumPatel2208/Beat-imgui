#include "document/DocumentSettings.h"
#include <sstream>

namespace Beat {

void DocumentSettings::set(const std::string& key, const std::string& value) {
    customData_[key] = value;
}

std::string DocumentSettings::get(const std::string& key) const {
    auto it = customData_.find(key);
    if (it != customData_.end()) {
        return it->second;
    }
    return "";
}

bool DocumentSettings::has(const std::string& key) const {
    return customData_.find(key) != customData_.end();
}

std::string DocumentSettings::serialize() const {
    // Simple JSON-like format
    std::ostringstream ss;
    ss << "{\n";
    ss << "  \"sceneNumbering\": " << (sceneNumbering_ ? "true" : "false") << ",\n";
    ss << "  \"sceneNumberStart\": " << sceneNumberStart_ << ",\n";
    ss << "  \"revisionLevel\": " << revisionLevel_ << ",\n";
    ss << "  \"pageSize\": \"" << (pageSize_ == PageSize::A4 ? "A4" : "USLetter") << "\"";
    
    if (!customData_.empty()) {
        for (const auto& pair : customData_) {
            ss << ",\n  \"" << pair.first << "\": \"" << pair.second << "\"";
        }
    }
    
    ss << "\n}";
    return ss.str();
}

void DocumentSettings::deserialize(const std::string& json) {
    // Simple parser - just look for key patterns
    // This is a simplified implementation
    
    if (json.find("\"sceneNumbering\": true") != std::string::npos) {
        sceneNumbering_ = true;
    } else if (json.find("\"sceneNumbering\": false") != std::string::npos) {
        sceneNumbering_ = false;
    }
    
    if (json.find("\"pageSize\": \"A4\"") != std::string::npos) {
        pageSize_ = PageSize::A4;
    } else {
        pageSize_ = PageSize::USLetter;
    }
    
    // Parse sceneNumberStart
    size_t pos = json.find("\"sceneNumberStart\":");
    if (pos != std::string::npos) {
        pos += 19; // length of "sceneNumberStart":
        while (pos < json.size() && (json[pos] == ' ' || json[pos] == '\t')) pos++;
        int val = 0;
        while (pos < json.size() && json[pos] >= '0' && json[pos] <= '9') {
            val = val * 10 + (json[pos] - '0');
            pos++;
        }
        if (val > 0) sceneNumberStart_ = val;
    }
    
    // Parse revisionLevel
    pos = json.find("\"revisionLevel\":");
    if (pos != std::string::npos) {
        pos += 16;
        while (pos < json.size() && (json[pos] == ' ' || json[pos] == '\t')) pos++;
        int val = 0;
        while (pos < json.size() && json[pos] >= '0' && json[pos] <= '9') {
            val = val * 10 + (json[pos] - '0');
            pos++;
        }
        revisionLevel_ = val;
    }
}

} // namespace Beat
