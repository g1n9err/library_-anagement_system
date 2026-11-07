#include <iostream>
#include <memory>

#include "ConsoleUI.hpp"
#include "Library.hpp"
#include "PublicationFactory.hpp"
#include "Publications.hpp"

int main() {
    PublicationFactory factory;
    factory.registerType("Book", &Book::create);
    factory.registerType("Magazine", &Magazine::create);
    factory.registerType("DigitalBook", &DigitalBook::create);

    Library library;
    ConsoleUI ui(library, factory);

    ui.run();
    return 0;
}
