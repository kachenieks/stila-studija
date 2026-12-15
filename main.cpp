//  STILA STUDIJA - Katrīna Blažkova

#include <iostream>

int main() {
    int choice;

    do {
        std::cout << "\nSTILA STUDIJA\n";
        std::cout << "1) Sakt jaunu speli\n";
        std::cout << "0) Iziet\n";
        std::cout << "Izvele: ";

        if (!(std::cin >> choice)) {
            return 0;
        }

        switch (choice) {
            case 1:
                std::cout << "Spele tiek izstradata.\n";
                break;

            case 0:
                std::cout << "Uz redzesanos!\n";
                break;

            default:
                std::cout << "Nepareiza izvele!\n";
        }

    } while (choice != 0);

    return 0;
}

