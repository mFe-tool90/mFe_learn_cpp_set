# 25 — Windows Sistem Programlamaya Giriş

Win32 API; pencere, süreç, thread, dosya, kayıt defteri ve eşzamanlılık gibi Windows hizmetlerine C/C++ arayüzüdür. Standart C++ çapraz platform gereksinimini karşılıyorsa önce onu kullan; Win32'ye işletim sistemine özel özellik gerektiğinde in.

## Handle bir kaynak kimliğidir

Windows birçok kaynağı HANDLE ile temsil eder. Handle işin bitince uygun Close işleviyle bırakılmalıdır:

    #include <windows.h>

    class UniqueHandle {
    public:
        explicit UniqueHandle(HANDLE h = nullptr) : h_{h} {}
        ~UniqueHandle()
        {
            if (h_ != nullptr && h_ != INVALID_HANDLE_VALUE) {
                CloseHandle(h_);
            }
        }

        UniqueHandle(const UniqueHandle&) = delete;
        UniqueHandle& operator=(const UniqueHandle&) = delete;

        UniqueHandle(UniqueHandle&& other) noexcept
            : h_{std::exchange(other.h_, nullptr)} {}

        HANDLE get() const { return h_; }

    private:
        HANDLE h_;
    };

Bu öğretici sarmalayıcı bütün Windows handle türlerine körlemesine uygulanmaz; bazı API'ler farklı kapatma fonksiyonu ister. Örneğin registry anahtarında RegCloseKey, socket'te closesocket kullanılır. Kaynağın sözleşmesini belgeden kontrol et.

## Unicode

Yeni Windows kodunda geniş karakterli W fonksiyonlarını ve UTF-16 metni kullan:

    MessageBoxW(nullptr, L"Merhaba", L"C++", MB_OK);

UNICODE tanımlı olduğunda MessageBox makrosu MessageBoxW'ye eşlenir. A/W biçimlerini aynı modülde rastgele karıştırma. Uygulama içinde UTF-8 kullanıyorsan sınırda MultiByteToWideChar ve WideCharToMultiByte ile doğrulanmış dönüşüm yap; karakter başına sabit byte varsayma.

## Hata kodu

Bir Win32 çağrısı başarısız olduğunda dokümanda belirtilmişse hemen GetLastError al:

    HANDLE ham = CreateFileW(
        yol.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
        OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);

    if (ham == INVALID_HANDLE_VALUE) {
        const DWORD kod = GetLastError();
        throw std::system_error(
            static_cast<int>(kod), std::system_category(),
            "CreateFileW basarisiz");
    }
    UniqueHandle dosya{ham};

Her API GetLastError kullanmaz ve başarılı çağrı eski hata kodunu temizlemek zorunda değildir. Yalnız dokümanın söylediği başarısızlık yolunda oku.

## Süreç ve DLL sınırı

CreateProcessW komut satırı için değiştirilebilir buffer ve dikkatli tırnaklama kuralları ister. Kullanıcı girdisini shell komutuna metin birleştirmeyle sokma. DLL yüklerken arama yolu güvenliği önemlidir; tam veya güvenilir yol ve güncel yükleme bayrakları kullan.

DLL sınırından STL nesnesi geçirmek; farklı derleyici, runtime ve derleme ayarlarında ABI sorununa yol açabilir. Kararlı eklenti API'sinde C uyumlu fonksiyonlar, açık boyutlar ve aynı tarafta ayırıp serbest bırakma politikası düşün.

## Mesaj döngüsü

Klasik masaüstü penceresi mesaj tabanlıdır: GetMessage, TranslateMessage ve DispatchMessage ile olaylar WindowProc'a yönlenir. UI threadini uzun hesapla bloklama; işi arka planda yapıp sonucu güvenli mesajla UI'a ilet.

## Sık yapılan hatalar

- Handle ile pointerı aynı şey sanmak.
- Başarısızlık sentinel'inin nullptr mı INVALID_HANDLE_VALUE mı olduğunu kontrol etmemek.
- CloseHandle yerine yanlış kapatma fonksiyonu kullanmak.
- ANSI/UTF-16 dönüşümünde veri kaybını yok saymak.
- UI threadinde bloklayan I/O yapmak.

## Alıştırmalar

1. UniqueHandle sınıfına get, release ve reset davranışlarını testlerle ekle.
2. GetModuleFileNameW ile uygulama yolunu alıp std::filesystem::path olarak göster.
3. Salt okunur bir dosyanın boyutunu Win32 ve std::filesystem ile ayrı ayrı bul.
4. Pencere mesajı akışını kâğıt üzerinde main'den WindowProc'a çiz.

Resmî devam: [Microsoft Learn — Win32 ve C++ başlangıcı](https://learn.microsoft.com/en-us/windows/win32/learnwin32/learn-to-program-for-windows).

Sonraki ders: [Ağ programlama ve protokol düşüncesi](26_AG_PROGRAMLAMA.md).
