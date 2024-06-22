#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Menu_Bar.H>
#include <FL/Fl_Text_Editor.H>
#include <FL/Fl_Text_Buffer.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Native_File_Chooser.H>
#include <FL/fl_ask.H>
#include <FL/Fl_Box.H>
#include <iostream>
#include <fstream>
#include <string>

class TextEditor {
private:
    Fl_Window* window;
    Fl_Menu_Bar* menu;
    Fl_Text_Editor* editor;
    Fl_Text_Buffer* textBuffer;
    Fl_Text_Buffer* styleBuffer;
    Fl_Input* findInput;
    Fl_Button* findButton;
    Fl_Button* replaceButton;
    Fl_Input* replaceInput;
    std::string currentFile;
    bool isModified;

public:
    TextEditor(int w, int h, const char* title = "FLTK Text Editor") {
        currentFile = "";
        isModified = false;
        
        // Create main window
        window = new Fl_Window(w, h, title);
        
        // Create menu bar
        menu = new Fl_Menu_Bar(0, 0, w, 25);
        setupMenu();
        
        // Create search panel
        int searchY = 25;
        int searchH = 30;
        findInput = new Fl_Input(60, searchY, 200, searchH, "Find:");
        findButton = new Fl_Button(270, searchY, 80, searchH, "Find");
        replaceInput = new Fl_Input(450, searchY, 200, searchH, "Replace:");
        replaceButton = new Fl_Button(610, searchY, 80, searchH, "Replace");
        
        // Create text editor
        int editorY = searchY + searchH + 5;
        int editorH = h - editorY;
        editor = new Fl_Text_Editor(0, editorY, w, editorH);
        
        // Create text buffer
        textBuffer = new Fl_Text_Buffer();
        styleBuffer = new Fl_Text_Buffer();
        
        editor->buffer(textBuffer);
        editor->textfont(FL_COURIER);
        editor->textsize(12);
        
        // Set up callbacks
        setupCallbacks();
        
        window->end();
        window->show();
        
        updateTitle();
    }

    ~TextEditor() {
        delete textBuffer;
        delete styleBuffer;
    }

    void setupMenu() {
        menu->add("File/New", FL_CTRL + 'n', menu_cb, this);
        menu->add("File/Open", FL_CTRL + 'o', menu_cb, this);
        menu->add("File/Save", FL_CTRL + 's', menu_cb, this);
        menu->add("File/Save As", FL_CTRL + FL_SHIFT + 's', menu_cb, this);
        menu->add("File/Quit", FL_CTRL + 'q', menu_cb, this);
        
        menu->add("Edit/Cut", FL_CTRL + 'x', menu_cb, this);
        menu->add("Edit/Copy", FL_CTRL + 'c', menu_cb, this);
        menu->add("Edit/Paste", FL_CTRL + 'v', menu_cb, this);
        menu->add("Edit/Select All", FL_CTRL + 'a', menu_cb, this);
        
        menu->add("Search/Find", FL_CTRL + 'f', menu_cb, this);
        menu->add("Search/Find Next", FL_F + 3, menu_cb, this);
        menu->add("Search/Replace", FL_CTRL + 'r', menu_cb, this);
    }

    void setupCallbacks() {
        textBuffer->add_modify_callback(buffer_modified_cb, this);
        
        findButton->callback(find_cb, this);
        replaceButton->callback(replace_cb, this);
        
        // Enter key in find input
        findInput->callback(find_cb, this);
        replaceInput->callback(replace_cb, this);
    }

    void newFile() {
        if (checkSave()) {
            textBuffer->select(0, textBuffer->length());
            textBuffer->remove_selection();
            currentFile = "";
            isModified = false;
            updateTitle();
        }
    }

    void openFile() {
        if (!checkSave()) return;
        
        Fl_Native_File_Chooser fc;
        fc.title("Open File");
        fc.type(Fl_Native_File_Chooser::BROWSE_FILE);
        
        if (fc.show() == 0) {
            loadFile(fc.filename());
        }
    }

    void loadFile(const char* filename) {
        if (!filename) return;
        
        FILE* file = fopen(filename, "rb");
        if (!file) {
            fl_alert("Error: Could not open file %s", filename);
            return;
        }
        
        fseek(file, 0, SEEK_END);
        long size = ftell(file);
        fseek(file, 0, SEEK_SET);
        
        char* content = new char[size + 1];
        size_t read = fread(content, 1, size, file);
        content[read] = '\0';
        
        fclose(file);
        
        textBuffer->text(content);
        currentFile = filename;
        isModified = false;
        updateTitle();
        
        delete[] content;
    }

    void saveFile() {
        if (currentFile.empty()) {
            saveFileAs();
        } else {
            saveToFile(currentFile.c_str());
        }
    }

    void saveFileAs() {
        Fl_Native_File_Chooser fc;
        fc.title("Save File As");
        fc.type(Fl_Native_File_Chooser::BROWSE_SAVE_FILE);
        fc.options(Fl_Native_File_Chooser::SAVEAS_CONFIRM);
        
        if (fc.show() == 0) {
            saveToFile(fc.filename());
        }
    }

    void saveToFile(const char* filename) {
        if (!filename) return;
        
        FILE* file = fopen(filename, "wb");
        if (!file) {
            fl_alert("Error: Could not save file %s", filename);
            return;
        }
        
        const char* content = textBuffer->text();
        fwrite(content, 1, strlen(content), file);
        fclose(file);
        
        currentFile = filename;
        isModified = false;
        updateTitle();
    }

    bool checkSave() {
        if (!isModified) return true;
        
        int result = fl_choice("The current file has been modified.\nWould you like to save it?",
                              "Cancel", "Save", "Don't Save");
        
        switch (result) {
            case 0: return false; // Cancel
            case 1: saveFile(); return !isModified; // Save
            case 2: return true; // Don't Save
        }
        return true;
    }

    void quit() {
        if (checkSave()) {
            window->hide();
        }
    }

    void cut() {
        // Use FLTK's kf_cut function for text editor
        Fl::focus(editor);
        Fl::event_key(FL_Delete);
        editor->handle(FL_KEYBOARD);
    }

    void copy() {
        // Use FLTK's kf_copy function for text editor
        Fl::focus(editor);
        editor->handle(FL_KEYBOARD | 'c');
    }

    void paste() {
        // Use FLTK's kf_paste function for text editor
        Fl::focus(editor);
        editor->handle(FL_KEYBOARD | 'v');
    }

    void selectAll() {
        editor->insert_position(0);
        editor->insert_position(textBuffer->length());
        textBuffer->select(0, textBuffer->length());
    }

    void findText() {
        const char* search = findInput->value();
        if (!search || strlen(search) == 0) {
            fl_alert("Please enter text to find");
            return;
        }
        
        int pos = editor->insert_position();
        int found = textBuffer->search_forward(pos, search, &pos);
        
        if (found) {
            textBuffer->select(pos, pos + strlen(search));
            editor->insert_position(pos + strlen(search));
            editor->show_insert_position();
        } else {
            // Wrap around
            found = textBuffer->search_forward(0, search, &pos);
            if (found) {
                textBuffer->select(pos, pos + strlen(search));
                editor->insert_position(pos + strlen(search));
                editor->show_insert_position();
            } else {
                fl_alert("Text not found: %s", search);
            }
        }
    }

    void replaceText() {
        const char* search = findInput->value();
        const char* replace = replaceInput->value();
        
        if (!search || strlen(search) == 0) {
            fl_alert("Please enter text to find");
            return;
        }
        
        if (textBuffer->selected()) {
            int start, end;
            textBuffer->selection_position(&start, &end);
            char* selected = textBuffer->selection_text();
            
            if (strcmp(selected, search) == 0) {
                textBuffer->replace_selection(replace ? replace : "");
            }
            free(selected);
        }
        
        findText(); // Find next occurrence
    }

    void updateTitle() {
        std::string title = "FLTK Text Editor";
        if (!currentFile.empty()) {
            // Extract just the filename from the path
            size_t lastSlash = currentFile.find_last_of("/\\");
            if (lastSlash != std::string::npos) {
                title += " - " + currentFile.substr(lastSlash + 1);
            } else {
                title += " - " + currentFile;
            }
        }
        if (isModified) {
            title += " *";
        }
        window->label(title.c_str());
    }

    void setModified() {
        if (!isModified) {
            isModified = true;
            updateTitle();
        }
    }

    // Static callback functions
    static void menu_cb(Fl_Widget* w, void* data) {
        TextEditor* editor = static_cast<TextEditor*>(data);
        
        // For menu callbacks, we need to get the menu item differently
        Fl_Menu_Bar* menuBar = static_cast<Fl_Menu_Bar*>(w);
        const Fl_Menu_Item* item = menuBar->mvalue();
        
        if (!item) return;
        
        if (strcmp(item->label(), "New") == 0) editor->newFile();
        else if (strcmp(item->label(), "Open") == 0) editor->openFile();
        else if (strcmp(item->label(), "Save") == 0) editor->saveFile();
        else if (strcmp(item->label(), "Save As") == 0) editor->saveFileAs();
        else if (strcmp(item->label(), "Quit") == 0) editor->quit();
        else if (strcmp(item->label(), "Cut") == 0) editor->cut();
        else if (strcmp(item->label(), "Copy") == 0) editor->copy();
        else if (strcmp(item->label(), "Paste") == 0) editor->paste();
        else if (strcmp(item->label(), "Select All") == 0) editor->selectAll();
        else if (strcmp(item->label(), "Find") == 0) editor->findText();
        else if (strcmp(item->label(), "Find Next") == 0) editor->findText();
        else if (strcmp(item->label(), "Replace") == 0) editor->replaceText();
    }

    static void buffer_modified_cb(int pos, int nInserted, int nDeleted, 
                                  int nRestyled, const char* deletedText, 
                                  void* data) {
        TextEditor* editor = static_cast<TextEditor*>(data);
        editor->setModified();
    }

    static void find_cb(Fl_Widget* w, void* data) {
        TextEditor* editor = static_cast<TextEditor*>(data);
        editor->findText();
    }

    static void replace_cb(Fl_Widget* w, void* data) {
        TextEditor* editor = static_cast<TextEditor*>(data);
        editor->replaceText();
    }

    void run() {
        Fl::run();
    }
};

int main(int argc, char** argv) {
    TextEditor editor(800, 600, "FLTK Text Editor");
    
    // Open file from command line if provided
    if (argc > 1) {
        editor.loadFile(argv[1]);
    }
    
    editor.run();
    return 0;
}