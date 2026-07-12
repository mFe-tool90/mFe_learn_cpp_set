#include <cstdint>
#include <filesystem>
#include <iostream>
#include <map>
#include <string>
#include <string_view>
#include <vector>

namespace fs = std::filesystem;
using NativeString = fs::path::string_type;
using NativeView = std::basic_string_view<fs::path::value_type>;

struct IndexResult {
    std::uintmax_t totalBytes{};
    std::size_t fileCount{};
    std::size_t errorCount{};
    std::map<NativeString, std::size_t> extensionCounts;
    std::vector<fs::path> matches;
};

IndexResult indexDirectory(const fs::path& root, NativeView query) {
    IndexResult result;
    std::error_code error;
    fs::recursive_directory_iterator iterator{
        root, fs::directory_options::skip_permission_denied, error};
    const fs::recursive_directory_iterator end;

    while (iterator != end) {
        if (error) {
            ++result.errorCount;
            error.clear();
            iterator.increment(error);
            continue;
        }

        const auto& entry = *iterator;
        if (entry.is_regular_file(error)) {
            ++result.fileCount;
            result.totalBytes += entry.file_size(error);
            if (error) {
                ++result.errorCount;
                error.clear();
            }

            NativeString extension = entry.path().extension().native();
            if (extension.empty()) {
#ifdef _WIN32
                extension = L"<uzantısız>";
#else
                extension = "<uzantısız>";
#endif
            }
            ++result.extensionCounts[extension];

            const auto filename = entry.path().filename().native();
            if (!query.empty() && filename.find(query) != NativeString::npos) {
                result.matches.push_back(entry.path());
            }
        } else if (error) {
            ++result.errorCount;
            error.clear();
        }
        iterator.increment(error);
    }
    if (error) ++result.errorCount;
    return result;
}

int run(const fs::path& root, NativeView query) {
    if (!fs::is_directory(root)) {
#ifdef _WIN32
        std::wcerr << L"Geçerli bir klasör değil.\n";
#else
        std::cerr << "Geçerli bir klasör değil.\n";
#endif
        return 2;
    }

    const auto result = indexDirectory(root, query);
#ifdef _WIN32
    std::wcout << L"Dosya: " << result.fileCount << L"\nToplam byte: "
               << result.totalBytes << L"\nErişim hatası: " << result.errorCount << L"\n\n";
    for (const auto& [extension, count] : result.extensionCounts) {
        std::wcout << extension << L": " << count << L'\n';
    }
    if (!query.empty()) {
        std::wcout << L"\nEşleşmeler:\n";
        for (const auto& path : result.matches) std::wcout << path.native() << L'\n';
    }
#else
    std::cout << "Dosya: " << result.fileCount << "\nToplam byte: "
              << result.totalBytes << "\nErişim hatası: " << result.errorCount << "\n\n";
    for (const auto& [extension, count] : result.extensionCounts) {
        std::cout << extension << ": " << count << '\n';
    }
    if (!query.empty()) {
        std::cout << "\nEşleşmeler:\n";
        for (const auto& path : result.matches) std::cout << path.native() << '\n';
    }
#endif
    return 0;
}

#ifdef _WIN32
int wmain(int argc, wchar_t* argv[]) {
    if (argc < 2) {
        std::wcerr << L"Kullanım: dosya_indeksleyici <klasör> [aranan]\n";
        return 2;
    }
    const NativeString query = argc >= 3 ? argv[2] : L"";
    return run(fs::path{argv[1]}, query);
}
#else
int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Kullanım: dosya_indeksleyici <klasör> [aranan]\n";
        return 2;
    }
    const NativeString query = argc >= 3 ? argv[2] : "";
    return run(fs::path{argv[1]}, query);
}
#endif
