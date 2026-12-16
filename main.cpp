#include <iostream>
#include <string>
#include <vector>

struct Book {
    int id;
    std::string title;
    std::string author;
    bool available = true;
};

int main() {
    std::vector<Book> books;
    int choice = 0;

    do {
        std::cout << "\nLibrary Manager\n"
                  << "1. Add a book\n"
                  << "2. Display all books\n"
                  << "3. Search a book by ID\n"
                  << "4. Issue a book\n"
                  << "5. Return a book\n"
                  << "0. Exit\n"
                  << "Choose an option: ";

        if (!(std::cin >> choice)) {
            std::cout << "Invalid input. Please enter a menu number.\n";
            return 1;
        }
        std::cin.ignore(10000, '\n');

        if (choice == 1) {
            Book book{};
            std::cout << "Enter book ID: ";
            if (!(std::cin >> book.id)) {
                std::cout << "Invalid book ID.\n";
                return 1;
            }
            std::cin.ignore(10000, '\n');
            if (book.id <= 0) {
                std::cout << "Book ID must be positive.\n";
                continue;
            }

            bool duplicateId = false;
            for (const Book& existing : books) {
                if (existing.id == book.id) {
                    duplicateId = true;
                    break;
                }
            }
            if (duplicateId) {
                std::cout << "A book with that ID already exists.\n";
                continue;
            }

            std::cout << "Enter title: ";
            std::getline(std::cin, book.title);
            std::cout << "Enter author: ";
            std::getline(std::cin, book.author);
            books.push_back(book);
            std::cout << "Book added.\n";
        } else if (choice == 2) {
            if (books.empty()) {
                std::cout << "No books in the library.\n";
            } else {
                for (const Book& book : books) {
                    std::cout << "ID: " << book.id << " | Title: " << book.title
                              << " | Author: " << book.author << " | Status: "
                              << (book.available ? "Available" : "Issued") << '\n';
                }
            }
        } else if (choice == 3) {
            int id = 0;
            std::cout << "Enter book ID to search: ";
            if (!(std::cin >> id)) {
                std::cout << "Invalid book ID.\n";
                return 1;
            }
            std::cin.ignore(10000, '\n');

            bool found = false;
            for (const Book& book : books) {
                if (book.id == id) {
                    std::cout << "ID: " << book.id << " | Title: " << book.title
                              << " | Author: " << book.author << " | Status: "
                              << (book.available ? "Available" : "Issued") << '\n';
                    found = true;
                    break;
                }
            }
            if (!found) {
                std::cout << "Book not found.\n";
            }
        } else if (choice == 4 || choice == 5) {
            int id = 0;
            std::cout << "Enter book ID: ";
            if (!(std::cin >> id)) {
                std::cout << "Invalid book ID.\n";
                return 1;
            }
            std::cin.ignore(10000, '\n');

            bool found = false;
            for (Book& book : books) {
                if (book.id == id) {
                    if (choice == 4 && !book.available) {
                        std::cout << "Book is already issued.\n";
                    } else if (choice == 5 && book.available) {
                        std::cout << "Book is already available.\n";
                    } else {
                        book.available = choice == 5;
                        std::cout << (choice == 4 ? "Book issued.\n" : "Book returned.\n");
                    }
                    found = true;
                    break;
                }
            }
            if (!found) {
                std::cout << "Book not found.\n";
            }
        } else if (choice != 0) {
            std::cout << "Invalid menu option.\n";
        }
    } while (choice != 0);

    std::cout << "Goodbye.\n";
    return 0;
}
