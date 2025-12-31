# Beat ImGui

## Don't use this use [Obsidian MD](https://obsidian.md/) with [Fountain Plugin](https://github.com/chuangcaleb/obsidian-fountain-editor?tab=readme-ov-file) instead

This is a vibe-coded work in-progress, the original Beat application is brilliant and I always miss it when I'm away from my Mac. There isn't a decent `.fountain` editor on Windows or Linux and this is an effort to do that.

This mostly doesn't work in it's current state.

A cross-platform port of [Beat](https://github.com/lmparppei/Beat), the open-source screenwriting application, using Dear ImGui.

## Building

### Prerequisites

- CMake 3.20+
- C++17 compatible compiler
- OpenGL 3.3+ support

### Build Instructions

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

### Running

```bash
./bin/beat-imgui
# Or with a file:
./bin/beat-imgui path/to/screenplay.fountain
```

## Features

- Fountain screenplay format parsing
- Syntax highlighting for screenplay elements
- Outline sidebar with scene navigation
- Dark/Light theme support
- Open/Save Fountain files
- Cross-platform (Windows, macOS, Linux)

## Project Structure

```
Beat-imgui/
├── CMakeLists.txt          # Build configuration
├── src/
│   ├── main.cpp            # Entry point
│   ├── app/
│   │   ├── Application.*   # Main application
│   │   └── EditorWindow.*  # Editor window
│   ├── parser/
│   │   ├── LineType.*      # Line type enum
│   │   ├── Line.*          # Line class
│   │   ├── OutlineScene.*  # Outline scene
│   │   ├── FountainParser.*# Fountain parser
│   │   └── FountainRegexes.*# Regex patterns
│   ├── document/
│   │   ├── Document.*      # Document model
│   │   └── DocumentSettings.*
│   └── theme/
│       └── ThemeManager.*  # Theme system
└── assets/
    ├── fonts/              # Courier Prime fonts
    ├── themes/             # Theme files
    └── samples/            # Sample screenplays
```

## Dependencies

All dependencies are fetched automatically via CMake FetchContent:

- [Dear ImGui](https://github.com/ocornut/imgui) - UI framework
- [SDL2](https://github.com/libsdl-org/SDL) - Windowing and input
- [ImGuiColorTextEdit](https://github.com/BalazsJako/ImGuiColorTextEdit) - Text editor
- [Native File Dialog Extended](https://github.com/btzy/nativefiledialog-extended) - File dialogs
- [pugixml](https://github.com/zeux/pugixml) - XML parsing for FDX

## License

GPL-3.0, same as the original Beat project.

## Credits

- Original Beat by Lauri-Matti Parppei
- Parser based on ContinuousFountainParser by Hendrik Noeller
- Fountain format by John August and Nima Yousefi
