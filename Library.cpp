#include "Library.hpp"

#include <string>
#include <utility>

#include "LibraryExceptions.hpp"

void Library::addPublication(std::unique_ptr<Publication> pub) {
    std::string id = pub->getId();

    if (publications_.count(id) > 0) {
        throw DuplicateIdException(id);
    }

    publications_[id] = std::move(pub);
}

void Library::removePublication(const std::string& id) {
    getExisting(id);
    publications_.erase(id);
}

Publication* Library::findById(const std::string& id) const {
    std::map<std::string, std::unique_ptr<Publication>>::const_iterator it = publications_.find(id);
    if (it == publications_.end()) {
        return NULL;
    }
    return it->second.get();
}

Publication& Library::getExisting(const std::string& id) const {
    std::map<std::string, std::unique_ptr<Publication>>::const_iterator it = publications_.find(id);
    if (it == publications_.end()) {
        throw PublicationNotFoundException(id);
    }
    return *it->second;
}

void Library::borrowPublication(const std::string& id) {
    Publication& pub = getExisting(id);
    pub.borrowItem();
}

void Library::returnPublication(const std::string& id) {
    Publication& pub = getExisting(id);
    pub.returnItem();
}

void Library::displayAll(std::ostream& os) const {
    if (publications_.empty()) {
        os << "No publications in the library.\n";
        return;
    }

    for (const auto& entry : publications_) {
        entry.second->displayInfo(os);
    }
}

std::vector<Publication*> Library::search() const {
    std::vector<Publication*> results;

    if (searchStrategy_ == nullptr) {
        return results;
    }

    for (const auto& entry : publications_) {
        if (searchStrategy_->matches(*entry.second)) {
            results.push_back(entry.second.get());
        }
    }
    return results;
}

void Library::setSearchStrategy(std::unique_ptr<ISearchStrategy> strategy) {
    searchStrategy_ = std::move(strategy);
}

LibraryStatistics Library::getStatistics() const {
    LibraryStatistics s;
    s.total = static_cast<int>(publications_.size());

    for (const auto& entry : publications_) {
        s.byType[entry.second->getType()]++;

        if (entry.second->canBeBorrowed()) {
            if (entry.second->isBorrowed()) {
                s.borrowedPhysical++;
            } else {
                s.availablePhysical++;
            }
        }
    }
    return s;
}
