#ifndef LIBRARY_HPP
#define LIBRARY_HPP

#include <map>
#include <memory>
#include <ostream>
#include <string>
#include <vector>

#include "Publication.hpp"
#include "SearchStrategies.hpp"

struct LibraryStatistics {
    int total = 0;
    int availablePhysical = 0;
    int borrowedPhysical = 0;
    std::map<std::string, int> byType;
};

class Library {
private:
    std::map<std::string, std::unique_ptr<Publication>> publications_;
    std::unique_ptr<ISearchStrategy> searchStrategy_;

    Publication& getExisting(const std::string& id) const;

public:
    void addPublication(std::unique_ptr<Publication> pub);
    void removePublication(const std::string& id);
    Publication* findById(const std::string& id) const;

    void borrowPublication(const std::string& id);
    void returnPublication(const std::string& id);

    void displayAll(std::ostream& os) const;
    std::vector<Publication*> search() const;
    void setSearchStrategy(std::unique_ptr<ISearchStrategy> strategy);
    LibraryStatistics getStatistics() const;
};

#endif
