#include "document/Document.h"
#include "document/DocumentSettings.h"

#include <filesystem>

namespace Beat {

Document::Document()
    : parser_(std::make_unique<FountainParser>())
    , settings_(std::make_unique<DocumentSettings>()) {
}

Document::~Document() = default;

void Document::setText(const std::string& text) {
    if (text_ != text) {
        text_ = text;
        parser_->parseText(text);
        
        if (text_ != savedText_) {
            modified_ = true;
        }
    }
}

void Document::setFilePath(const std::string& path) {
    filePath_ = path;
}

std::string Document::displayName() const {
    if (filePath_.empty()) {
        return "Untitled";
    }
    
    std::filesystem::path p(filePath_);
    return p.filename().string();
}

} // namespace Beat
