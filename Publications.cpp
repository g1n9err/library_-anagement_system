#include "Publications.hpp"

#include <memory>
#include <ostream>
#include <string>

#include "PublicationFactory.hpp"

Book::Book(std::string id, std::string title, int year, std::string author)
    : PhysicalPublication(id, title, year)
    , author_(author) {
}

std::string Book::getType() const {
    return "Book";
}

void Book::displayInfo(std::ostream& os) const {
    os << getId() << " | " << getTitle() << " | " << getYear()
       << " | " << getType() << " | author: " << author_;
    if (isBorrowed()) {
        os << " [Borrowed]";
    } else {
        os << " [Available]";
    }
    os << "\n";
}

std::unique_ptr<Publication> Book::create(const PublicationData& data) {
    return std::make_unique<Book>(data.id, data.title, data.year, data.author);
}

Magazine::Magazine(std::string id, std::string title, int year, int issueNumber)
    : PhysicalPublication(id, title, year)
    , issueNumber_(issueNumber) {
}

std::string Magazine::getType() const {
    return "Magazine";
}

void Magazine::displayInfo(std::ostream& os) const {
    os << getId() << " | " << getTitle() << " | " << getYear()
       << " | " << getType() << " | issue: " << issueNumber_;
    if (isBorrowed()) {
        os << " [Borrowed]";
    } else {
        os << " [Available]";
    }
    os << "\n";
}

std::unique_ptr<Publication> Magazine::create(const PublicationData& data) {
    return std::make_unique<Magazine>(data.id, data.title, data.year, data.issueNumber);
}

DigitalBook::DigitalBook(std::string id, std::string title, int year, std::string fileFormat)
    : Publication(id, title, year)
    , fileFormat_(fileFormat) {
}

std::string DigitalBook::getType() const {
    return "DigitalBook";
}

void DigitalBook::displayInfo(std::ostream& os) const {
    os << getId() << " | " << getTitle() << " | " << getYear()
       << " | " << getType() << " | format: " << fileFormat_
       << " [Always accessible]"
       << "\n";
}

std::unique_ptr<Publication> DigitalBook::create(const PublicationData& data) {
    return std::make_unique<DigitalBook>(data.id, data.title, data.year, data.fileFormat);
}
