# 26 — Ağ Programlama ve Protokol Düşüncesi

Ağ programlama yalnız socket açmak değildir. İki tarafın mesaj sınırı, sürüm, zaman aşımı, hata ve güvenlik kurallarında anlaşması gerekir; bu anlaşmaya protokol denir.

## TCP ve UDP

TCP sıralı ve güvenilir bir **byte akışı** sunar. Mesaj sınırını korumaz: tek send, karşı tarafta birden fazla recv ile gelebilir veya birkaç send tek recv'de birleşebilir. UDP datagram sınırını korur fakat teslim, sıra ve tekillik garantisi vermez.

Bu yüzden TCP'de çerçeveleme gerekir. Yaygın yöntemler:

- Sabit uzunluklu mesaj.
- Yeni satır gibi ayraç; kaçış ve maksimum uzunluk gerekir.
- Önce sabit boyutlu uzunluk, sonra payload.
- Kendini tanımlayan format; yine boyut sınırı gerekir.

## Uzunluk önekli mesaj

Varsayalım ilk dört byte ağ byte sırasındaki payload uzunluğu olsun. Alıcı:

1. Dört byte tamamlanana kadar okur.
2. Uzunluğu host sırasına çevirir.
3. Sıfır, üst sınır ve taşma kontrollerini yapar.
4. Tam payload gelene kadar okur.
5. Ancak sonra parser'a verir.

    constexpr std::uint32_t enBuyukMesaj = 64 * 1024;

    if (uzunluk > enBuyukMesaj) {
        return ProtokolHatasi::cokBuyuk;
    }

Tek recv çağrısının istenen bütün byte'ları döndüreceğini varsayma. Bağlantı düzgün kapanırsa sıfır, kesilirse hata gelebilir. Partial send de ele alınmalıdır.

## Winsock yaşam döngüsü

Windows'ta süreç önce WSAStartup çağırır, sonunda WSACleanup yapar. Socket INVALID_SOCKET ile başarısız olabilir ve closesocket ile kapanır. Bu kaynakları ayrı RAII sınıflarına bağlamak erken dönüşte sızıntıyı önler.

Adres çözümlemede getaddrinfo kullan; IPv4 adresini elle parçalamaya kilitlenme. Ağ işlemleri bloklayabilir, bu yüzden timeout/cancellation ve UI thread ayrımı planla.

## Asenkron mimari

Her bağlantı için thread küçük öğretici sunucuda anlaşılır olabilir, binlerce bağlantıda ölçeklenmez. Windows IOCP, platforma özel yüksek performans modelidir. Boost.Asio veya standalone Asio gibi kütüphaneler async işlemleri daha taşınabilir soyutlayabilir. Hangi modeli seçersen seç, callback/coroutine nesnelerinin yaşam süresini açık tasarla.

## Güvenlik

Şifreleme protokolünü kendin yazma. Kimlik doğrulama ve gizlilik gerekiyorsa güncel TLS kütüphanesi kullan, sertifika doğrulamasını kapatma. Gelen veri güvenilmezdir:

- Uzunluk ve sayı taşmasını kontrol et.
- Parser'a derinlik ve kaynak limiti koy.
- Timeout ve hız sınırı uygula.
- Log'a parola veya token yazma.
- Protokol sürümünü ve bilinmeyen mesaj davranışını belirle.

## Sık yapılan hatalar

- TCP paketini uygulama mesajı sanmak.
- recv sonucu kadar byte yerine bufferın tamamını işlemek.
- Host/network byte sırasını unutmak.
- Sonsuz bekleme ve sınırsız buffer büyümesi.
- Ağ threadinden UI nesnesine doğrudan erişmek.

## Alıştırmalar

1. Byte akışını parçalı veren testlerle uzunluk önekli çerçeve çözücü yaz.
2. Mesaj boyutu, boş mesaj ve bağlantı kopması testleri ekle.
3. Yerel makinede basit echo client/server kur; üretim güvenliği iddia etme.
4. Sohbet protokolü için sürüm, mesaj türü, maksimum boyut ve hata tablosu yaz.

Windows için resmî başlangıç: [Microsoft Learn — Getting started with Winsock](https://learn.microsoft.com/en-us/windows/win32/winsock/getting-started-with-winsock).

Sonraki ders: [Güvenli ve dayanıklı C++](27_GUVENLI_CPP.md).
