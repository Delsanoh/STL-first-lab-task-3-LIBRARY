#include "Library.h"
#include <iostream>
#include <string>
#include <limits>

void displayMenu() {
    std::cout << "\n=== БИБЛИОТЕКА КНИГ ===" << std::endl;
    std::cout << "1. Добавить книгу" << std::endl;
    std::cout << "2. Удалить книгу" << std::endl;
    std::cout << "3. Найти книгу по названию" << std::endl;
    std::cout << "4. Найти книги по автору" << std::endl;
    std::cout << "5. Добавить автора к книге" << std::endl;
    std::cout << "6. Удалить автора из книги" << std::endl;
    std::cout << "7. Показать все книги" << std::endl;
    std::cout << "8. Загрузить книги из файла" << std::endl;
    std::cout << "9. Сохранить книги в файл" << std::endl;
    std::cout << "0. Выход" << std::endl;
    std::cout << "Выберите действие: ";
}

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

Book createBookFromInput() {
    Book book;

    std::cout << "Введите номер УДК (целое число): ";
    std::cin >> book.udcNumber;
    clearInput();

    std::cout << "Введите название книги: ";
    std::getline(std::cin, book.title);

    std::cout << "Введите год издания: ";
    std::cin >> book.year;
    clearInput();

    char addMore;
    do {
        Author author;
        std::cout << "\nДобавление автора:" << std::endl;
        std::cout << "Фамилия: ";
        std::getline(std::cin, author.lastName);
        std::cout << "Имя: ";
        std::getline(std::cin, author.firstName);
        std::cout << "Отчество: ";
        std::getline(std::cin, author.middleName);

        book.addAuthor(author);

        std::cout << "Добавить еще одного автора? (y/n): ";
        std::cin >> addMore;
        clearInput();
    } while (addMore == 'y' || addMore == 'Y');

    return book;
}

Author createAuthorFromInput() {
    Author author;
    std::cout << "Введите данные автора:" << std::endl;
    std::cout << "Фамилия: ";
    std::getline(std::cin, author.lastName);
    std::cout << "Имя: ";
    std::getline(std::cin, author.firstName);
    std::cout << "Отчество: ";
    std::getline(std::cin, author.middleName);

    return author;
}

int main() {
    std::setlocale(LC_ALL, "Russian");
    Library library;
    int choice;

    // Загружаем тестовые данные при запуске
    std::cout << "Загрузка тестовых данных..." << std::endl;
    library.loadFromFile("books.txt");

    do {
        displayMenu();
        std::cin >> choice;
        clearInput();

        switch (choice) {
        case 1: { // Добавить книгу
            Book newBook = createBookFromInput();
            if (library.addBook(newBook)) {
                std::cout << "Книга успешно добавлена!" << std::endl;
            }
            else {
                std::cout << "Не удалось добавить книгу." << std::endl;
            }
            break;
        }

        case 2: { // Удалить книгу
            std::cout << "Удалить по: 1 - УДК, 2 - названию: ";
            int deleteChoice;
            std::cin >> deleteChoice;
            clearInput();

            bool success = false;
            if (deleteChoice == 1) {
                int udc;
                std::cout << "Введите УДК книги для удаления: ";
                std::cin >> udc;
                success = library.deleteBook(udc);
            }
            else if (deleteChoice == 2) {
                std::string title;
                std::cout << "Введите название книги для удаления: ";
                std::getline(std::cin, title);
                success = library.deleteBook(title);
            }
            else {
                std::cout << "Неверный выбор!" << std::endl;
                break;
            }

            if (success) {
                std::cout << "Книга успешно удалена!" << std::endl;
            }
            else {
                std::cout << "Книга не найдена." << std::endl;
            }
            break;
        }

        case 3: { // Поиск по названию
            std::string title;
            std::cout << "Введите название или часть названия для поиска: ";
            std::getline(std::cin, title);

            auto foundBooks = library.searchByTitle(title);
            if (foundBooks.empty()) {
                std::cout << "Книги с названием, содержащим \"" << title << "\", не найдены." << std::endl;
            }
            else {
                std::cout << "\n=== НАЙДЕНО " << foundBooks.size() << " КНИГ ===" << std::endl;
                int counter = 1;
                for (const auto& book : foundBooks) {
                    std::cout << "\nКнига #" << counter++ << ":";
                    book.printBook();
                }
            }
            break;
        }

        case 4: { // Поиск по автору
            std::string lastName, firstName;
            std::cout << "Введите фамилию автора: ";
            std::getline(std::cin, lastName);
            std::cout << "Введите имя автора (оставьте пустым, если не важно): ";
            std::getline(std::cin, firstName);

            library.printBooksByAuthor(lastName, firstName);
            break;
        }

        case 5: { // Добавить автора к книге
            std::cout << "Добавить автора к книге по: 1 - УДК, 2 - названию: ";
            int addChoice;
            std::cin >> addChoice;
            clearInput();

            Author newAuthor = createAuthorFromInput();

            bool success = false;
            if (addChoice == 1) {
                int udc;
                std::cout << "Введите УДК книги: ";
                std::cin >> udc;
                clearInput();
                success = library.addAuthorToBook(udc, newAuthor);
            }
            else if (addChoice == 2) {
                std::string title;
                std::cout << "Введите название книги: ";
                std::getline(std::cin, title);
                success = library.addAuthorToBook(title, newAuthor);
            }
            else {
                std::cout << "Неверный выбор!" << std::endl;
                break;
            }

            if (success) {
                std::cout << "Автор успешно добавлен к книге!" << std::endl;
            }
            else {
                std::cout << "Книга не найдена или автор уже есть в списке." << std::endl;
            }
            break;
        }

        case 6: { // Удалить автора из книги
            std::cout << "Удалить автора из книги по: 1 - УДК, 2 - названию: ";
            int removeChoice;
            std::cin >> removeChoice;
            clearInput();

            std::string lastName, firstName;
            std::cout << "Введите фамилию автора для удаления: ";
            std::getline(std::cin, lastName);
            std::cout << "Введите имя автора (оставьте пустым, если не важно): ";
            std::getline(std::cin, firstName);

            bool success = false;
            if (removeChoice == 1) {
                int udc;
                std::cout << "Введите УДК книги: ";
                std::cin >> udc;
                clearInput();
                success = library.removeAuthorFromBook(udc, lastName, firstName);
            }
            else if (removeChoice == 2) {
                std::string title;
                std::cout << "Введите название книги: ";
                std::getline(std::cin, title);
                success = library.removeAuthorFromBook(title, lastName, firstName);
            }
            else {
                std::cout << "Неверный выбор!" << std::endl;
                break;
            }

            if (success) {
                std::cout << "Автор успешно удален из книги!" << std::endl;
            }
            else {
                std::cout << "Книга не найдена или автор отсутствует в списке." << std::endl;
            }
            break;
        }

        case 7: // Показать все книги
            library.printAllBooks();
            break;

        case 8: { // Загрузить из файла
            std::string filename;
            std::cout << "Введите имя файла для загрузки (по умолчанию: books.txt): ";
            std::getline(std::cin, filename);
            if (filename.empty()) filename = "books.txt";

            library.loadFromFile(filename);
            break;
        }

        case 9: { // Сохранить в файл
            std::string filename;
            std::cout << "Введите имя файла для сохранения (по умолчанию: books.txt): ";
            std::getline(std::cin, filename);
            if (filename.empty()) filename = "books.txt";

            library.saveToFile(filename);
            break;
        }

        case 0:
            std::cout << "Выход из программы. Сохраняем данные..." << std::endl;
            library.saveToFile("books.txt");
            std::cout << "До свидания!" << std::endl;
            break;

        default:
            std::cout << "Неверный выбор. Попробуйте снова." << std::endl;
        }

    } while (choice != 0);

    return 0;
}