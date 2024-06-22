# FLTK Text Editor

A lightweight, cross-platform text editor built with FLTK (Fast Light Toolkit) for Linux systems.

![FLTK Text Editor](https://img.shields.io/badge/FLTK-Text%20Editor-blue?style=for-the-badge)

## Features

- 📝 **Basic Text Editing**: Create, edit, and save text files
- 💾 **File Operations**: New, Open, Save, Save As with native file dialogs
- ✂️ **Edit Functions**: Cut, Copy, Paste, Select All with keyboard shortcuts
- 🔍 **Search & Replace**: Find text with wrap-around and replace functionality
- ⌨️ **Keyboard Shortcuts**: Common shortcuts for efficient editing
- 📁 **Command Line Support**: Open files directly from command line
- 🎯 **Simple Interface**: Clean and intuitive user interface

## Screenshot

![alt text](assets/image.png)

## Installation

### Prerequisites

- **FLTK 1.3.x** or later
- **C++11** compatible compiler
- **Linux** with X11

### Install FLTK

**Ubuntu/Debian:**
```bash
sudo apt-get update
sudo apt-get install libfltk1.3-dev g++ make
```

**Fedora/RHEL:**
```bash
sudo dnf install fltk-devel gcc-c++ make
```

**Arch Linux:**
```bash
sudo pacman -S fltk
```

### Build from Source

1. **Clone or download the source files:**
   ```bash
   git clone <repository-url>
   cd fltk-text-editor
   ```

2. **Build using Make:**
   ```bash
   make
   ```

3. **Run the application:**
   ```bash
   ./fltk_text_editor
   ```

### Alternative Build Methods

**Using CMake (if CMakeLists.txt is available):**
```bash
mkdir build
cd build
cmake ..
make
```

**Manual Compilation:**
```bash
g++ -std=c++11 -o fltk_text_editor main.cpp `fltk-config --cxxflags --ldflags`
```

## Usage

### Basic Operations

1. **Creating a new file**: `File → New` or `Ctrl+N`
2. **Opening a file**: `File → Open` or `Ctrl+O`
3. **Saving a file**: `File → Save` or `Ctrl+S`
4. **Saving as**: `File → Save As` or `Ctrl+Shift+S`

### Editing

- **Cut**: `Ctrl+X`
- **Copy**: `Ctrl+C`
- **Paste**: `Ctrl+V`
- **Select All**: `Ctrl+A`

### Search & Replace

- **Find**: `Ctrl+F`
- **Find Next**: `F3`
- **Replace**: `Ctrl+R`

### Command Line

Open files directly from the command line:
```bash
./fltk_text_editor                    # Start with empty document
./fltk_text_editor example.txt        # Open specific file
./fltk_text_editor /path/to/file.cpp  # Open file with full path
```

## Keyboard Shortcuts

| Function | Shortcut |
|----------|----------|
| New File | `Ctrl+N` |
| Open File | `Ctrl+O` |
| Save File | `Ctrl+S` |
| Save As | `Ctrl+Shift+S` |
| Quit | `Ctrl+Q` |
| Cut | `Ctrl+X` |
| Copy | `Ctrl+C` |
| Paste | `Ctrl+V` |
| Select All | `Ctrl+A` |
| Find | `Ctrl+F` |
| Replace | `Ctrl+R` |
| Find Next | `F3` |

## Project Structure

```
fltk-text-editor/
├── main.cpp          # Main source code
├── Makefile          # Build configuration
├── CMakeLists.txt    # CMake build configuration
└── README.md         # This file
```

## Technical Details

- **Framework**: FLTK 1.3.x
- **Language**: C++11
- **Widgets**: Fl_Text_Editor, Fl_Text_Buffer, Fl_Menu_Bar, Fl_Native_File_Chooser
- **Font**: Courier (monospaced)
- **License**: MIT (see LICENSE file)

## Features in Detail

### File Management
- Native file dialogs for open/save operations
- Modified file detection with save prompts
- Support for large text files
- Command line file loading

### Text Editing
- Monospaced font for code editing
- Full clipboard support
- Efficient text buffer management
- Unlimited undo/redo (via FLTK's built-in system)

### Search & Replace
- Forward search with wrap-around
- Case-sensitive text matching
- Interactive replace functionality
- Visual text selection

## Troubleshooting

### Common Issues

1. **"fltk-config not found"**
   ```bash
   sudo apt-get install libfltk1.3-dev  # Ubuntu/Debian
   ```

2. **Compilation errors**
   - Ensure FLTK development packages are installed
   - Check C++11 compatibility
   - Verify FLTK version (1.3.x or later)

3. **Runtime issues**
   - Ensure X11 is running
   - Check file permissions for the executable

### Dependencies Verification

Verify FLTK installation:
```bash
fltk-config --version
pkg-config --modversion fltk
```

## Contributing

1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Test the build
5. Submit a pull request

## License

This project is licensed under the MIT License - see the LICENSE file for details.

## Acknowledgments

- [FLTK Team](https://www.fltk.org/) for the excellent cross-platform toolkit
- Open source community for inspiration and best practices

---

**Happy Coding!** 🚀

For questions or issues, please open an issue in the project repository.