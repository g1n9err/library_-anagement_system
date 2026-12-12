#include "ConsoleUI.hpp"

#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "LibraryExceptions.hpp"
#include "SearchStrategies.hpp"

static std::vector<std::string> tokenize(const std::string& line) {
    std::vector<std::string> tokens;
    std::stringstream ss(line);
    std::string word;

    while (ss >> word) {
        tokens.push_back(word);
    }
    return tokens;
}

static void printHelp() {
    std::cout << "Commands:\n"
              << "  add <Book|Magazine|DigitalBook> <id> <title> <year> [author|issue|format]\n"
              << "  remove <id> | info <id> | list\n"
              << "  borrow <id> | return <id>\n"
              << "  search title <text> | search year <yyyy>\n"
              << "  stats | help | exit\n";
}

ConsoleUI::ConsoleUI(Library& library, PublicationFactory& factory)
    : library_(library)
    , factory_(factory) {}

void ConsoleUI::run() {
    std::string line;
    std::cout << "Library Management System (type 'help' for commands)\n";

    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) {
            break;
        }
        if (!parseAndExecute(line)) {
            break;
        }
    }
    std::cout << "Goodbye!\n";
}

bool ConsoleUI::parseAndExecute(const std::string& line) {
    std::vector<std::string> tokens = tokenize(line);
    if (tokens.empty()) {
        return true;
    }

    std::string cmd = tokens[0];
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());

    try {
        if (cmd == "add") {
            handleAdd(args);
        } else if (cmd == "remove") {
            handleRemove(args);
        } else if (cmd == "info") {
            handleInfo(args);
        } else if (cmd == "borrow") {
            handleBorrow(args);
        } else if (cmd == "return") {
            handleReturn(args);
        } else if (cmd == "search") {
            handleSearch(args);
        } else if (cmd == "stats") {
            handleStats(args);
        } else if (cmd == "list") {
            library_.displayAll(std::cout);
        } else if (cmd == "help") {
            printHelp();
        } else if (cmd == "exit") {
            return false;
        } else {
            std::cout << "Unknown command: " << cmd << " (type 'help')\n";
        }
    } catch (const LibraryException& e) {
        std::cout << "Error: " << e.what() << "\n";
    } catch (const std::exception& e) {
        std::cout << "Invalid input: " << e.what() << "\n";
    }
    return true;
}

void ConsoleUI::handleAdd(const std::vector<std::string>& args) {
    if (args.size() < 4) {
        std::cout << "Usage: add <Book|Magazine|DigitalBook> <id> <title> <year> [extra]\n";
        return;
    }

    PublicationData data;
    data.id = args[1];
    data.title = args[2];
    data.year = std::stoi(args[3]);

    if (args.size() > 4) {
        if (args[0] == "Magazine") {
            data.issueNumber = std::stoi(args[4]);
        } else if (args[0] == "DigitalBook") {
            data.fileFormat = args[4];
        } else {
            data.author = args[4];
        }
    }

    std::unique_ptr<Publication> pub = factory_.create(args[0], data);
    library_.addPublication(std::move(pub));
    std::cout << "Publication " << data.id << " registered successfully.\n";
}

void ConsoleUI::handleRemove(const std::vector<std::string>& args) {
    if (args.empty()) {
        std::cout << "Usage: remove <id>\n";
        return;
    }

    library_.removePublication(args[0]);
    std::cout << "Publication " << args[0] << " removed.\n";
}

void ConsoleUI::handleInfo(const std::vector<std::string>& args) {
    if (args.empty()) {
        std::cout << "Usage: info <id>\n";
        return;
    }

    Publication* pub = library_.findById(args[0]);
    if (pub == NULL) {
        std::cout << "No publication with ID " << args[0] << "\n";
        return;
    }
    pub->displayInfo(std::cout);
}

void ConsoleUI::handleBorrow(const std::vector<std::string>& args) {
    if (args.empty()) {
        std::cout << "Usage: borrow <id>\n";
        return;
    }

    library_.borrowPublication(args[0]);
    std::cout << "Publication " << args[0] << " borrowed successfully.\n";
}

void ConsoleUI::handleReturn(const std::vector<std::string>& args) {
    if (args.empty()) {
        std::cout << "Usage: return <id>\n";
        return;
    }

    library_.returnPublication(args[0]);
    std::cout << "Publication " << args[0] << " returned successfully.\n";
}

void ConsoleUI::handleSearch(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        std::cout << "Usage: search title <text> | search year <yyyy>\n";
        return;
    }

    if (args[0] == "title") {
        library_.setSearchStrategy(std::make_unique<TitleSearchStrategy>(args[1]));
    } else if (args[0] == "year") {
        library_.setSearchStrategy(std::make_unique<YearSearchStrategy>(std::stoi(args[1])));
    } else {
        std::cout << "Usage: search title <text> | search year <yyyy>\n";
        return;
    }

    printSearchResults(library_.search());
}

void ConsoleUI::handleStats(const std::vector<std::string>&) {
    LibraryStatistics s = library_.getStatistics();

    std::cout << "Total publications: " << s.total << "\n";
    for (const auto& entry : s.byType) {
        std::cout << " - " << entry.first << ": " << entry.second << "\n";
    }
    std::cout << "Available physical: " << s.availablePhysical << "\n";
    std::cout << "Borrowed physical: " << s.borrowedPhysical << "\n";
}

void ConsoleUI::printSearchResults(const std::vector<Publication*>& results) const {
    if (results.empty()) {
        std::cout << "No publications found.\n";
        return;
    }

    for (const Publication* pub : results) {
        pub->displayInfo(std::cout);
    }
    std::cout << "(" << results.size() << " found)\n";
}
