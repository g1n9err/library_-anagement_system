#ifndef SEARCHSTRATEGIES_HPP
#define SEARCHSTRATEGIES_HPP

#include <string>

#include "Publication.hpp"

class ISearchStrategy {
public:
    virtual bool matches(const Publication& pub) const = 0;
    virtual std::string describeCriteria() const = 0;

    virtual ~ISearchStrategy() {
    }
};

class TitleSearchStrategy : public ISearchStrategy {
private:
    std::string substring_;

public:
    explicit TitleSearchStrategy(std::string substring)
        : substring_(substring) {
    }

    bool matches(const Publication& pub) const override {
        return pub.getTitle().find(substring_) != std::string::npos;
    }

    std::string describeCriteria() const override {
        return "title contains " + substring_;
    }
};

class YearSearchStrategy : public ISearchStrategy {
private:
    int year_;

public:
    explicit YearSearchStrategy(int year)
        : year_(year) {
    }

    bool matches(const Publication& pub) const override {
        return pub.getYear() == year_;
    }

    std::string describeCriteria() const override {
        return "publication year is " + std::to_string(year_);
    }
};

#endif
