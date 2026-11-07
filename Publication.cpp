#include "Publication.hpp"

#include "LibraryExceptions.hpp"

Publication::Publication(std::string id, std::string title, int year)
    : id_(id)
    , title_(title)
    , year_(year) {
}

const std::string& Publication::getId() const {
    return id_;
}

const std::string& Publication::getTitle() const {
    return title_;
}

int Publication::getYear() const {
    return year_;
}

bool Publication::canBeBorrowed() const {
    return false;
}

bool Publication::isBorrowed() const {
    return false;
}

void Publication::borrowItem() {
    throw DigitalPublicationException(getId());
}

void Publication::returnItem() {
    throw DigitalPublicationException(getId());
}

Publication::~Publication() {
}

PhysicalPublication::PhysicalPublication(std::string id, std::string title, int year)
    : Publication(id, title, year)
    , borrowed_(false) {
}

bool PhysicalPublication::canBeBorrowed() const {
    return true;
}

bool PhysicalPublication::isBorrowed() const {
    return borrowed_;
}

void PhysicalPublication::borrowItem() {
    if (borrowed_) {
        throw AlreadyBorrowedException(getId());
    }
    borrowed_ = true;
}

void PhysicalPublication::returnItem() {
    if (!borrowed_) {
        throw NotBorrowedException(getId());
    }
    borrowed_ = false;
}
