#ifndef PUBLICATIONS_HPP
#define PUBLICATIONS_HPP

#include <memory>
#include <ostream>
#include <string>

#include "Publication.hpp"

struct PublicationData;

class Book : public PhysicalPublication {
private:
    std::string author_;

public:
    Book(std::string id, std::string title, int year, std::string author);

    std::string getType() const override;
    void displayInfo(std::ostream& os) const override;

    static std::unique_ptr<Publication> create(const PublicationData& data);
};

class Magazine : public PhysicalPublication {
private:
    int issueNumber_;

public:
    Magazine(std::string id, std::string title, int year, int issueNumber);

    std::string getType() const override;
    void displayInfo(std::ostream& os) const override;

    static std::unique_ptr<Publication> create(const PublicationData& data);
};

class DigitalBook : public Publication {
private:
    std::string fileFormat_;

public:
    DigitalBook(std::string id, std::string title, int year, std::string fileFormat);

    std::string getType() const override;
    void displayInfo(std::ostream& os) const override;

    static std::unique_ptr<Publication> create(const PublicationData& data);
};

#endif
