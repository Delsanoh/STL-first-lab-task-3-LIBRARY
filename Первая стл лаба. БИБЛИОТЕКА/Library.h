#ifndef LIBRARY_H
#define LIBRARY_H

#include <iostream>
#include <string>
#include <list>
#include <vector>
#include <algorithm>

// Структура для хранения информации об авторе
struct Author {
    std::string lastName;
    std::string firstName;
    std::string middleName;

    Author() = default;
    Author(const std::string& ln, const std::string& fn, const std::string& mn);

    std::string getFullName() const;
    bool operator<(const Author& other) const;
    bool operator==(const Author& other) const;
};

// Структура для хранения информации о книге
struct Book {
    int udcNumber;                    // номер УДК
    std::list<Author> authors;        // список авторов
    std::string title;                // название книги
    int year;                         // год издания

    Book() : udcNumber(0), year(0) {}
    Book(int udc, const std::list<Author>& auth, const std::string& t, int y);

    void printBook() const;
    bool hasAuthor(const std::string& lastName, const std::string& firstName = "") const;
    void addAuthor(const Author& author);
    bool removeAuthor(const std::string& lastName, const std::string& firstName = "");
};

// Класс для работы с библиотекой
class Library {
private:
    std::list<Book> books;  // список книг, упорядоченный по названию

    // Вспомогательные функции
    void sortBooks();
    void sortAuthorsInBooks();
    std::list<Book>::iterator findBookByUDC(int udc);
    std::list<Book>::iterator findBookByTitle(const std::string& title);

public:
    // Основные операции
    bool addBook(const Book& book);
    bool deleteBook(int udc);
    bool deleteBook(const std::string& title);

    // Поиск
    std::vector<Book> searchByTitle(const std::string& title) const;
    std::vector<Book> searchByAuthor(const std::string& authorLastName,
        const std::string& authorFirstName = "") const;

    // Работа с авторами
    bool addAuthorToBook(int udc, const Author& author);
    bool addAuthorToBook(const std::string& title, const Author& author);
    bool removeAuthorFromBook(int udc, const std::string& lastName,
        const std::string& firstName = "");
    bool removeAuthorFromBook(const std::string& title, const std::string& lastName,
        const std::string& firstName = "");

    // Загрузка/сохранение
    bool loadFromFile(const std::string& filename);
    bool saveToFile(const std::string& filename) const;

    // Вывод информации
    void printAllBooks() const;
    void printBooksByAuthor(const std::string& authorLastName,
        const std::string& authorFirstName = "") const;
    size_t getBookCount() const { return books.size(); }
};

#endif 