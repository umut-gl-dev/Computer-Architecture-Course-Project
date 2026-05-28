#ifndef TEXTEDITOR_HPP
#define TEXTEDITOR_HPP

#include <string>
#include "Storage.hpp"

class TextEditor {
public:
    static void open(const std::string& filename, const std::string& user, Storage& storage, bool appendMode = false);
};

#endif // TEXTEDITOR_HPP
