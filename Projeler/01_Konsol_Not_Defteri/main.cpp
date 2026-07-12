#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <optional>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

struct Note {
    int id{};
    std::string title;
    std::string text;
};

class NoteStore {
public:
    explicit NoteStore(std::filesystem::path path) : path_{std::move(path)} {}

    void load() {
        notes_.clear();
        std::ifstream input{path_};
        if (!input) return;

        std::string line;
        while (std::getline(input, line)) {
            std::istringstream row{line};
            Note note;
            if (row >> note.id >> std::quoted(note.title) >> std::quoted(note.text)) {
                notes_.push_back(std::move(note));
            }
        }
    }

    void save() const {
        const auto temporary = path_.string() + ".tmp";
        {
            std::ofstream output{temporary, std::ios::trunc};
            if (!output) throw std::runtime_error{"Geçici kayıt dosyası açılamadı"};
            for (const auto& note : notes_) {
                output << note.id << ' ' << std::quoted(note.title) << ' '
                       << std::quoted(note.text) << '\n';
            }
            if (!output) throw std::runtime_error{"Notlar yazılamadı"};
        }

        std::error_code error;
        std::filesystem::remove(path_, error);
        error.clear();
        std::filesystem::rename(temporary, path_, error);
        if (error) throw std::runtime_error{"Geçici dosya asıl dosyanın yerine alınamadı"};
    }

    int add(std::string title, std::string text) {
        const int id = nextId();
        notes_.push_back(Note{id, std::move(title), std::move(text)});
        return id;
    }

    bool remove(int id) {
        const auto oldSize = notes_.size();
        std::erase_if(notes_, [id](const Note& note) { return note.id == id; });
        return notes_.size() != oldSize;
    }

    std::vector<Note> search(std::string_view query) const {
        std::vector<Note> result;
        std::copy_if(notes_.begin(), notes_.end(), std::back_inserter(result),
            [query](const Note& note) {
                return note.title.find(query) != std::string::npos ||
                       note.text.find(query) != std::string::npos;
            });
        return result;
    }

    const std::vector<Note>& all() const noexcept { return notes_; }

private:
    int nextId() const {
        int largest = 0;
        for (const auto& note : notes_) largest = std::max(largest, note.id);
        return largest + 1;
    }

    std::filesystem::path path_;
    std::vector<Note> notes_;
};

std::optional<int> readInt(std::string_view prompt) {
    std::cout << prompt;
    int value{};
    if (std::cin >> value) {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return value;
    }
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return std::nullopt;
}

void printNotes(const std::vector<Note>& notes) {
    if (notes.empty()) {
        std::cout << "Kayıt yok.\n";
        return;
    }
    for (const auto& note : notes) {
        std::cout << "[" << note.id << "] " << note.title << "\n    " << note.text << "\n";
    }
}

int main() {
    try {
        NoteStore store{"notlar.db"};
        store.load();

        for (;;) {
            std::cout << "\n1) Listele  2) Ekle  3) Ara  4) Sil  0) Çık\n";
            const auto choice = readInt("Seçim: ");
            if (!choice) {
                std::cout << "Lütfen sayı gir.\n";
                continue;
            }
            if (*choice == 0) break;

            if (*choice == 1) {
                printNotes(store.all());
            } else if (*choice == 2) {
                std::string title;
                std::string text;
                std::cout << "Başlık: ";
                std::getline(std::cin, title);
                std::cout << "Metin: ";
                std::getline(std::cin, text);
                if (title.empty()) {
                    std::cout << "Başlık boş olamaz.\n";
                    continue;
                }
                std::cout << "Oluşturulan kimlik: " << store.add(title, text) << '\n';
                store.save();
            } else if (*choice == 3) {
                std::string query;
                std::cout << "Arama: ";
                std::getline(std::cin, query);
                printNotes(store.search(query));
            } else if (*choice == 4) {
                const auto id = readInt("Silinecek kimlik: ");
                if (id && store.remove(*id)) {
                    store.save();
                    std::cout << "Silindi.\n";
                } else {
                    std::cout << "Not bulunamadı.\n";
                }
            } else {
                std::cout << "Geçersiz seçim.\n";
            }
        }
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Hata: " << error.what() << '\n';
        return 1;
    }
}

