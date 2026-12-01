#include <algorithm>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

struct Book {
    std::string id;
    std::string title;
    std::string author;
    std::string publisher;
    bool available;
    bool borrowedByStudent;
};

const std::string studentId = "007";
const int loanLimit = 2;

std::vector<Book> makeBooks() {
    return {
        {"01", "judul1", "pengarang1", "penerbit1", true, false},
        {"02", "judul2", "pengarang2", "penerbit2", false, true},
        {"03", "judul3", "pengarang3", "penerbit3", false, false},
        {"04", "judul4", "pengarang4", "penerbit4", false, true},
    };
}

int findBook(const std::vector<Book>& books, const std::string& id) {
    for (int i = 0; i < static_cast<int>(books.size()); ++i) {
        if (books[i].id == id) return i;
    }
    return -1;
}

int studentLoanCount(const std::vector<Book>& books) {
    int count = 0;
    for (const Book& book : books) {
        if (book.borrowedByStudent) ++count;
    }
    return count;
}

std::string readLine() {
    std::string value;
    std::getline(std::cin, value);
    return value;
}

void showMenu() {
    std::cout << "\nPilihan menu:\n"
              << "    1. Lihat tabel ('T')\n"
              << "    2. Lihat pinjaman saya ('S')\n"
              << "    3. Pinjam buku ('P')\n"
              << "    4. Kembalikan buku ('K')\n"
              << "    5. Keluar ('L')\n"
              << "Your input: ";
}

void showTable(const std::vector<Book>& books) {
    std::cout << "\nID | JUDUL  | PENGARANG   | PENERBIT   | TERSEDIA\n"
              << "--------------------------------------------------\n";
    for (const Book& book : books) {
        std::cout << std::left << std::setw(2) << book.id << " | "
                  << std::setw(6) << book.title << " | "
                  << std::setw(11) << book.author << " | "
                  << std::setw(10) << book.publisher << " | "
                  << (book.available ? 1 : 0) << '\n';
    }
}

void showStudentLoans(const std::vector<Book>& books) {
    std::cout << "\nNomor siswa " << studentId << " sedang meminjam buku ";
    bool first = true;
    for (const Book& book : books) {
        if (!book.borrowedByStudent) continue;
        if (!first) std::cout << ", ";
        std::cout << book.id;
        first = false;
    }
    if (first) std::cout << "(tidak ada)";
    std::cout << '\n';
}

void borrowBook(std::vector<Book>& books) {
    if (studentLoanCount(books) >= loanLimit) {
        std::cout << "Anda sudah meminjam 2 buku, tidak bisa meminjam lagi\n";
        return;
    }

    std::cout << "\nTulis ID buku yang akan dipinjam:\nYour input: ";
    const std::string id = readLine();
    const int index = findBook(books, id);
    if (index == -1) {
        std::cout << "Mohon maaf buku " << id << " tidak ada di dalam daftar\n";
    } else if (!books[index].available) {
        std::cout << "Mohon maaf buku sedang dipinjam.\n";
    } else {
        books[index].available = false;
        books[index].borrowedByStudent = true;
        std::cout << "\nSiswa " << studentId << " telah berhasil meminjam buku " << id << "\n";
    }
}

void returnBook(std::vector<Book>& books) {
    std::cout << "\nTulis ID buku yang akan dikembalikan:\nYour input: ";
    const std::string id = readLine();
    const int index = findBook(books, id);
    if (index == -1 || !books[index].borrowedByStudent) {
        std::cout << "Buku " << id << " tidak tercatat sebagai pinjaman siswa " << studentId << "\n";
        return;
    }
    books[index].available = true;
    books[index].borrowedByStudent = false;
    std::cout << "\nSiswa " << studentId << " telah berhasil mengembalikan buku " << id << "\n";
}

int main() {
    std::vector<Book> books = makeBooks();
    std::cout << "Selamat datang di perpustakaan sekolah!\n";

    while (true) {
        showMenu();
        std::string choice = readLine();
        std::transform(choice.begin(), choice.end(), choice.begin(),
                       [](unsigned char ch) { return static_cast<char>(std::toupper(ch)); });

        if (choice == "T") {
            showTable(books);
        } else if (choice == "S") {
            showStudentLoans(books);
        } else if (choice == "P") {
            borrowBook(books);
        } else if (choice == "K") {
            returnBook(books);
        } else if (choice == "L") {
            std::cout << "\nProgram ditutup\nTerima kasih\n";
            break;
        } else {
            std::cout << "Input tidak ada di pilihan menu\n";
        }
    }
    return 0;
}
