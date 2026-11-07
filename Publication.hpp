#ifndef PUBLICATION_HPP
#define PUBLICATION_HPP

#include <ostream>
#include <string>

class Publication {
private:
    std::string id_;
    std::string title_;
    int year_;

public:
    Publication(std::string id, std::string title, int year);

    const std::string& getId() const;
    const std::string& getTitle() const;
    int getYear() const;

    virtual std::string getType() const = 0;
    virtual void displayInfo(std::ostream& os) const = 0;

    virtual bool canBeBorrowed() const;
    virtual bool isBorrowed() const;
    virtual void borrowItem();
    virtual void returnItem();

    virtual ~Publication();
};

class PhysicalPublication : public Publication {
private:
    bool borrowed_;

public:
    PhysicalPublication(std::string id, std::string title, int year);

    bool canBeBorrowed() const override;
    bool isBorrowed() const override;

    void borrowItem() override;
    void returnItem() override;
};

#endif
