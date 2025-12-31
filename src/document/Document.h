#pragma once

#include "parser/FountainParser.h"
#include <string>
#include <memory>

namespace Beat {

class DocumentSettings;

/// Document class - represents a Fountain screenplay document
class Document {
public:
    Document();
    ~Document();
    
    /// Get the document text
    const std::string& text() const { return text_; }
    
    /// Set the document text (triggers reparse)
    void setText(const std::string& text);
    
    /// Get the parser
    FountainParser* parser() { return parser_.get(); }
    const FountainParser* parser() const { return parser_.get(); }
    
    /// File path
    const std::string& filePath() const { return filePath_; }
    void setFilePath(const std::string& path);
    
    /// Get display name (filename or "Untitled")
    std::string displayName() const;
    
    /// Modification tracking
    bool isModified() const { return modified_; }
    void markModified() { modified_ = true; }
    void markSaved() { modified_ = false; savedText_ = text_; }
    
    /// Document settings
    DocumentSettings* settings() { return settings_.get(); }
    const DocumentSettings* settings() const { return settings_.get(); }
    
private:
    std::string text_;
    std::string savedText_;
    std::string filePath_;
    
    std::unique_ptr<FountainParser> parser_;
    std::unique_ptr<DocumentSettings> settings_;
    
    bool modified_ = false;
};

} // namespace Beat
