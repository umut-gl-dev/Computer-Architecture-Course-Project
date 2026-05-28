#include "TextEditor.hpp"
#include <iostream>

void TextEditor::open(const std::string& filename, const std::string& user, Storage& storage, bool appendMode) {
    if (filename.empty()) {
        std::cout << "Usage: edit <filename> [-a]\n";
        return;
    }

    std::cout << "--- BMO Text Editor (Type ':wq' to save & exit, ':q' to quit) ---\n";
    std::string modeStr = appendMode ? "APPEND" : "OVERWRITE";
    std::cout << "Editing: " << filename << " [" << modeStr << "]\n";
    
    std::string content = "";
    // If append, load existing
    if (appendMode) {
        content = storage.readFile(filename, user);
        if (content == "Error: File not found.") content = ""; 
        else if (content == "Error: Permission Denied.") {
            std::cout << "Permission Denied.\n";
            return;
        }
    }
    
    std::cout << "-- Content --\n" << content << "\n---------------------\n";
    std::cout << "(Enter text lines below)\n";
    
    std::string newContent = "";
    std::string line;
    
    while (true) {
        std::getline(std::cin, line);
        if (line == ":wq") {
            // If append, we write the NEW content to the END.
            // Storage::writeFile supports append flag.
            // But wait, my logic in Storage was `std::ofstream ofs(target, mode);`.
            // If appendMode is true, we should pass `newContent` to `writeFile` with append=true.
            // If overwrite, we pass `newContent` with append=false.
            // However, in overwrite mode, the user expects to see previous content and edit it?
            // "Console based notepad" usually implies just writing new stuff or appending.
            // Complex cursor editing is hard in std::cin.
            // So "Overwrite" here effectively means "Replace File Content with what I type now".
            storage.writeFile(filename, newContent, user, appendMode);
            std::cout << "Saved.\n";
            break;
        }
        if (line == ":q") {
            std::cout << "Discarded changes.\n";
            break;
        }
        
        if (!newContent.empty()) newContent += "\n";
        newContent += line;
    }
}
