#include "Library.h"
#include <fstream>
#include <sstream>
#include <iomanip>

// ==================== РЕАЛИЗАЦИЯ AUTHOR ====================

Author::Author(const std::string& ln, const std::string& fn, const std::string& mn)
    : lastName(ln), firstName(fn), middleName(mn) {
}

std::string Author::getFullName() const {
    return lastName + " " + firstName + " " + middleName;
}

bool Author::operator<(const Author& other) const {
    if (lastName != other.lastName)
        return lastName < other.lastName;
    if (firstName != other.firstName)
        return firstName < other.firstName;
    return middleName < other.middleName;
}

bool Author::operator==(const Author& other) const {
    return lastName == other.lastName &&
        firstName == other.firstName &&
        middleName == other.middleName;
}

// ==================== РЕАЛИЗАЦИЯ BOOK ====================

Book::Book(int udc, const std::list<Author>& auth, const std::string& t, int y)
    : udcNumber(udc), authors(auth), title(t), year(y) {
    authors.sort();
}

void Book::printBook() const {
    std::cout << "\nУДК: " << udcNumber << std::endl;
    std::cout << "Название: " << title << std::endl;
    std::cout << "Год издания: " << year << std::endl;

    std::cout << "Авторы: ";
    if (authors.empty()) {
        std::cout << "Нет авторов";
    }
    else {
        int count = 0;
        for (const auto& author : authors) {
            std::cout << author.getFullName();
            if (++count < authors.size())
                std::cout << "; ";
        }
    }
    std::cout << std::endl;
}

bool Book::hasAuthor(const std::string& lastName, const std::string& firstName) const {
    for (const auto& author : authors) {
        if (author.lastName == lastName) {
            if (firstName.empty() || author.firstName == firstName) {
                return true;
            }
        }
    }
    return false;
}

void Book::addAuthor(const Author& author) {
    // Проверяем, нет ли уже такого автора
    for (const auto& a : authors) {
        if (a == author) {
            std::cout << "Автор уже есть в списке!" << std::endl;
            return;
        }
    }

    authors.push_back(author);
    authors.sort();
}

bool Book::removeAuthor(const std::string& lastName, const std::string& firstName) {
    for (auto it = authors.begin(); it != authors.end(); ++it) {
        if (it->lastName == lastName) {
            if (firstName.empty() || it->firstName == firstName) {
                authors.erase(it);
                return true;
            }
        }
    }
    return false;
}

// ==================== РЕАЛИЗАЦИЯ LIBRARY ====================

void Library::sortBooks() {
    books.sort([](const Book& a, const Book& b) {
        return a.title < b.title;
        });
}

void Library::sortAuthorsInBooks() {
    for (auto& book : books) {
        book.authors.sort();
    }
}

std::list<Book>::iterator Library::findBookByUDC(int udc) {
    for (auto it = books.begin(); it != books.end(); ++it) {
        if (it->udcNumber == udc) {
            return it;
        }
    }
    return books.end();
}

std::list<Book>::iterator Library::findBookByTitle(const std::string& title) {
    for (auto it = books.begin(); it != books.end(); ++it) {
        if (it->title == title) {
            return it;
        }
    }
    return books.end();
}

bool Library::addBook(const Book& book) {
    // Проверяем, нет ли книги с таким же УДК
    if (findBookByUDC(book.udcNumber) != books.end()) {
        std::cout << "Книга с УДК " << book.udcNumber << " уже существует!" << std::endl;
        return false;
    }

    // Проверяем, нет ли книги с таким же названием
    if (findBookByTitle(book.title) != books.end()) {
        std::cout << "Книга с названием \"" << book.title << "\" уже существует!" << std::endl;
        return false;
    }

    books.push_back(book);
    sortBooks();
    sortAuthorsInBooks();
    return true;
}

bool Library::deleteBook(int udc) {
    auto it = findBookByUDC(udc);
    if (it != books.end()) {
        books.erase(it);
        return true;
    }
    return false;
}

bool Library::deleteBook(const std::string& title) {
    auto it = findBookByTitle(title);
    if (it != books.end()) {
        books.erase(it);
        return true;
    }
    return false;
}

std::vector<Book> Library::searchByTitle(const std::string& title) const {
    std::vector<Book> result;

    for (const auto& book : books) {
        if (book.title.find(title) != std::string::npos) {
            result.push_back(book);
        }
    }

    return result;
}

std::vector<Book> Library::searchByAuthor(const std::string& authorLastName,
    const std::string& authorFirstName) const {
    std::vector<Book> result;

    for (const auto& book : books) {
        if (book.hasAuthor(authorLastName, authorFirstName)) {
            result.push_back(book);
        }
    }

    return result;
}

bool Library::addAuthorToBook(int udc, const Author& author) {
    auto it = findBookByUDC(udc);
    if (it != books.end()) {
        it->addAuthor(author);
        sortAuthorsInBooks();
        return true;
    }
    return false;
}

bool Library::addAuthorToBook(const std::string& title, const Author& author) {
    auto it = findBookByTitle(title);
    if (it != books.end()) {
        it->addAuthor(author);
        sortAuthorsInBooks();
        return true;
    }
    return false;
}

bool Library::removeAuthorFromBook(int udc, const std::string& lastName,
    const std::string& firstName) {
    auto it = findBookByUDC(udc);
    if (it != books.end()) {
        return it->removeAuthor(lastName, firstName);
    }
    return false;
}

bool Library::removeAuthorFromBook(const std::string& title, const std::string& lastName,
    const std::string& firstName) {
    auto it = findBookByTitle(title);
    if (it != books.end()) {
        return it->removeAuthor(lastName, firstName);
    }
    return false;
}

bool Library::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Ошибка открытия файла: " << filename << std::endl;
        return false;
    }

    std::string line;
    int lineCount = 0;

    while (std::getline(file, line)) {
        lineCount++;
        if (line.empty()) continue;

        std::istringstream iss(line);
        std::string token;

        // Формат: УДК|Название|Год|Авторы (Фамилия:Имя:Отчество;Фамилия:Имя:Отчество)

        std::vector<std::string> parts;
        while (std::getline(iss, token, '|')) {
            parts.push_back(token);
        }

        if (parts.size() < 3) {
            std::cout << "Ошибка в строке " << lineCount << ": недостаточно данных" << std::endl;
            continue;
        }

        try {
            int udc = std::stoi(parts[0]);
            std::string title = parts[1];
            int year = std::stoi(parts[2]);

            std::list<Author> authors;
            if (parts.size() > 3) {
                std::istringstream authorsStream(parts[3]);
                std::string authorToken;

                while (std::getline(authorsStream, authorToken, ';')) {
                    std::istringstream authorStream(authorToken);
                    std::vector<std::string> authorParts;
                    std::string namePart;

                    while (std::getline(authorStream, namePart, ':')) {
                        authorParts.push_back(namePart);
                    }

                    if (authorParts.size() >= 3) {
                        authors.push_back(Author(authorParts[0], authorParts[1], authorParts[2]));
                    }
                }
            }

            Book book(udc, authors, title, year);
            if (!addBook(book)) {
                std::cout << "Не удалось добавить книгу из строки " << lineCount << std::endl;
            }

        }
        catch (const std::exception& e) {
            std::cout << "Ошибка в строке " << lineCount << ": " << e.what() << std::endl;
        }
    }

    file.close();
    std::cout << "Загружено " << books.size() << " книг из файла " << filename << std::endl;
    return true;
}

bool Library::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cout << "Ошибка создания файла: " << filename << std::endl;
        return false;
    }

    for (const auto& book : books) {
        file << book.udcNumber << "|"
            << book.title << "|"
            << book.year << "|";

        int authorCount = 0;
        for (const auto& author : book.authors) {
            if (authorCount > 0) file << ";";
            file << author.lastName << ":"
                << author.firstName << ":"
                << author.middleName;
            authorCount++;
        }

        file << std::endl;
    }

    file.close();
    std::cout << "Сохранено " << books.size() << " книг в файл " << filename << std::endl;
    return true;
}

void Library::printAllBooks() const {
    if (books.empty()) {
        std::cout << "Библиотека пуста." << std::endl;
        return;
    }

    std::cout << "\n=== ВСЕ КНИГИ В БИБЛИОТЕКЕ (" << books.size() << ") ===" << std::endl;
    int counter = 1;
    for (const auto& book : books) {
        std::cout << "\nКнига #" << counter++ << ":";
        book.printBook();
    }
}

void Library::printBooksByAuthor(const std::string& authorLastName,
    const std::string& authorFirstName) const {
    auto foundBooks = searchByAuthor(authorLastName, authorFirstName);

    if (foundBooks.empty()) {
        std::string name = authorLastName;
        if (!authorFirstName.empty()) name += " " + authorFirstName;
        std::cout << "Книги автора \"" << name << "\" не найдены." << std::endl;
        return;
    }

    std::cout << "\n=== КНИГИ АВТОРА: " << authorLastName;
    if (!authorFirstName.empty()) std::cout << " " << authorFirstName;
    std::cout << " (" << foundBooks.size() << ") ===" << std::endl;

    int counter = 1;
    for (const auto& book : foundBooks) {
        std::cout << "\nКнига #" << counter++ << ":";
        book.printBook();
    }
}