# Library Management System

A small console application written in C++17 for managing a library. It supports three publication types (Book, Magazine, DigitalBook), borrowing and returning, searching by title or year, and simple statistics.

## How to Compile and Run

I compiled it with g++:

```bash
g++ -std=c++17 *.cpp -o library
./library
```

## Architecture and Design

I divided the publications into a small class hierarchy:

* Publication is the abstract base class. It stores the id, the title and the year, and declares virtual functions like getType, displayInfo, borrowItem and returnItem.
* PhysicalPublication inherits from Publication. It keeps the private borrowed_ flag and the whole borrow and return logic.
* Book and Magazine inherit from PhysicalPublication. DigitalBook inherits directly from Publication because it can never be borrowed, so it has no borrowed state at all.

All data members are private and I access them through getters. The destructor of Publication is virtual, so deleting through a base pointer is safe.

## Design Patterns Used

Strategy Pattern. The Library holds a std::unique_ptr<ISearchStrategy> with the current search criterion. I wrote TitleSearchStrategy and YearSearchStrategy. To switch the criterion I just replace the strategy object, the Library code stays the same.

Factory Pattern. The PublicationFactory keeps a std::map<std::string, CreatorFn> where CreatorFn is a pointer to a creator function. Every type is registered in main with factory.registerType("Book", &Book::create). Adding a new type later needs only one new class and one line in main.

## Memory Management

I store all publications as std::unique_ptr<Publication> inside a std::map, so every object deletes itself automatically and there are no memory leaks. When I pass a publication to the Library I use std::move to transfer ownership. There are no manual new and delete calls in the program.

## Demo Scenarios

Paste these lines after the program starts:

```text
add Book B001 Effective_Modern_C++ 2014 Scott
add Magazine M001 Tech_Monthly 2024 5
add DigitalBook D001 C++_Templates 2022 PDF

borrow B001
return B001

search title C++
search year 2024
```

Borrowing a digital book is not allowed and throws an exception:

```text
> borrow D001
Error: Library error: digital publication 'D001' cannot be borrowed or returned
```

## Assumptions

* Search by title is case sensitive and looks for a partial match.
* Digital books are always accessible and cannot be borrowed or returned.
* Titles are entered without spaces, I use underscore instead (for example Effective_Modern_C++).
* All data lives in memory only and disappears when the program exits.
