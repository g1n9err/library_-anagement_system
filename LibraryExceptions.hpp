#ifndef LIBRARYEXCEPTIONS_HPP
#define LIBRARYEXCEPTIONS_HPP

#include <stdexcept>
#include <string>

class LibraryException : public std::runtime_error {
public:
    explicit LibraryException(const std::string& message)
        : std::runtime_error("Library error: " + message) {
    }
};

class DuplicateIdException : public LibraryException {
public:
    explicit DuplicateIdException(const std::string& id)
        : LibraryException("duplicate publication ID '" + id + "'") {
    }
};

class PublicationNotFoundException : public LibraryException {
public:
    explicit PublicationNotFoundException(const std::string& id)
        : LibraryException("publication with ID '" + id + "' not found") {
    }
};

class AlreadyBorrowedException : public LibraryException {
public:
    explicit AlreadyBorrowedException(const std::string& id)
        : LibraryException("publication '" + id + "' is already borrowed") {
    }
};

class NotBorrowedException : public LibraryException {
public:
    explicit NotBorrowedException(const std::string& id)
        : LibraryException("publication '" + id + "' is not borrowed") {
    }
};

class DigitalPublicationException : public LibraryException {
public:
    explicit DigitalPublicationException(const std::string& id)
        : LibraryException("digital publication '" + id + "' cannot be borrowed or returned") {
    }
};

class UnknownPublicationTypeException : public LibraryException {
public:
    explicit UnknownPublicationTypeException(const std::string& typeName)
        : LibraryException("unknown publication type '" + typeName + "'") {
    }
};

#endif
