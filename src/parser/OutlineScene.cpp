#include "parser/OutlineScene.h"

namespace Beat {

OutlineScene::OutlineScene(std::shared_ptr<Line> headingLine)
    : line_(headingLine) {
}

std::shared_ptr<OutlineScene> OutlineScene::create(std::shared_ptr<Line> line) {
    return std::make_shared<OutlineScene>(line);
}

LineType OutlineScene::type() const {
    return line_ ? line_->type() : LineType::Empty;
}

std::string OutlineScene::string() const {
    return line_ ? line_->string() : "";
}

std::string OutlineScene::stringForDisplay() const {
    return line_ ? line_->stringForDisplay() : "";
}

std::string OutlineScene::sceneNumber() const {
    return line_ ? line_->sceneNumber() : "";
}

void OutlineScene::setSceneNumber(const std::string& num) {
    if (line_) {
        line_->setSceneNumber(num);
    }
}

std::string OutlineScene::color() const {
    return line_ ? line_->color() : "";
}

std::vector<OutlineScene*> OutlineScene::siblings() const {
    if (!parent_) return {};
    
    std::vector<OutlineScene*> result;
    for (const auto& child : parent_->children_) {
        if (child.get() != this) {
            result.push_back(child.get());
        }
    }
    return result;
}

size_t OutlineScene::sectionDepth() const {
    return line_ ? line_->sectionDepth() : 0;
}

void OutlineScene::setSectionDepth(size_t depth) {
    if (line_) {
        line_->setSectionDepth(depth);
    }
}

size_t OutlineScene::position() const {
    return line_ ? line_->position() : 0;
}

int OutlineScene::timeLength() const {
    // Estimate based on line count - 1 page ≈ 55 lines ≈ 1 minute
    // Return in eighths of a page
    if (lines_.empty()) return 1;
    
    int lineCount = 0;
    for (const auto& line : lines_) {
        if (line->type() != LineType::Empty) {
            lineCount++;
        }
    }
    
    // Roughly 7 lines per eighth of a page
    return std::max(1, lineCount / 7);
}

std::string OutlineScene::typeAsString() const {
    switch (type()) {
        case LineType::Heading: return "heading";
        case LineType::Section: return "section";
        case LineType::Synopsis: return "synopsis";
        default: return "unknown";
    }
}

} // namespace Beat
