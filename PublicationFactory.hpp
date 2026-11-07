#ifndef PUBLICATIONFACTORY_HPP
#define PUBLICATIONFACTORY_HPP

#include <map>
#include <memory>
#include <string>

#include "LibraryExceptions.hpp"
#include "Publication.hpp"

struct PublicationData {
    std::string id;
    std::string title;
    int year;
    std::string author;
    int issueNumber;
    std::string fileFormat;
};

using CreatorFn = std::unique_ptr<Publication> (*)(const PublicationData&);

class PublicationFactory {
private:
    std::map<std::string, CreatorFn> creators_;

public:
    void registerType(const std::string& typeName, CreatorFn creator) {
        creators_[typeName] = creator;
    }

    std::unique_ptr<Publication> create(const std::string& typeName,
                                        const PublicationData& data) const {
        std::map<std::string, CreatorFn>::const_iterator it = creators_.find(typeName);
        if (it == creators_.end()) {
            throw UnknownPublicationTypeException(typeName);
        }
        return it->second(data);
    }
};

#endif
