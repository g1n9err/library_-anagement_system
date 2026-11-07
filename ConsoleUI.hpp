#ifndef CONSOLEUI_HPP
#define CONSOLEUI_HPP

#include <string>
#include <vector>

#include "Library.hpp"
#include "PublicationFactory.hpp"

class ConsoleUI {
private:
    Library& library_;
    PublicationFactory& factory_;

    bool parseAndExecute(const std::string& line);

    void handleAdd(const std::vector<std::string>& args);
    void handleRemove(const std::vector<std::string>& args);
    void handleInfo(const std::vector<std::string>& args);
    void handleBorrow(const std::vector<std::string>& args);
    void handleReturn(const std::vector<std::string>& args);
    void handleSearch(const std::vector<std::string>& args);
    void handleStats(const std::vector<std::string>& args);

    void printSearchResults(const std::vector<Publication*>& results) const;

public:
    ConsoleUI(Library& library, PublicationFactory& factory);

    void run();
};

#endif
