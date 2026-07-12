# 28 — Windows Kernel Sürücüsü Öğrenme Yolu

Kernel sürücüsü, işletim sisteminin en yetkili alanında çalışır. Küçük bir yaşam süresi veya sınır hatası yalnız uygulamayı değil bütün sistemi etkileyebilir. Bu ders bir “hemen sürücü kur” tarifi değil; güvenli laboratuvara giden ön koşul ve kavram haritasıdır.

## Önce gerçekten sürücü gerekiyor mu?

Microsoft'un güvenlik rehberi ilk olarak daha düşük riskli seçeneği değerlendirmeyi önerir. Hazır sınıf sürücüsü, kullanıcı modu uygulaması, Windows hizmeti veya UMDF ihtiyacı karşılıyorsa kernel modu seçme. Donanım türünün Microsoft belgelerinde önerilen sürücü modelini izle.

## Ön koşullar

- C ve C++ pointer, bit işlemi, callback ve yaşam süresi.
- Win32 handle, thread, senkronizasyon ve hata kodları.
- İşletim sistemi: sanal bellek, süreç/thread, privilege, interrupt ve I/O.
- Debugger: call stack, register, dump ve semboller.
- Güvenli kod: integer overflow, buffer sınırı, race ve threat model.

Bu klasörde önce [Windows sistem](25_WINDOWS_SISTEM_PROGRAMLAMA.md), [eşzamanlılık](20_THREAD_MUTEX_ASYNC_ATOMIC.md) ve [güvenlik](27_GUVENLI_CPP.md) derslerini tamamla.

## UMDF, KMDF ve WDM

Windows Driver Frameworks; UMDF ve KMDF seçenekleriyle birçok altyapı işini yönetir. Yeni cihaz işlev sürücüsünde teknoloji belgesi UMDF/KMDF öneriyorsa framework kullan. Ham WDM, daha fazla ayrıntı ve hata yüzeyi taşır; sırf “daha düşük seviye” olduğu için seçilmez.

## KMDF zihinsel modeli

- DriverEntry: Framework sürücüyü başlatırken giriş noktası.
- EvtDeviceAdd: Eşleşen cihaz için aygıt nesnesi kurulumu.
- Queue: I/O isteklerinin yönlendirildiği framework nesnesi.
- EvtIoRead/EvtIoWrite/EvtIoDeviceControl: İstek callbackleri.
- WDFOBJECT: Parent-child yaşam süresi ve framework tarafından yönetilen nesneler.
- IRQL: Kodun hangi kesme seviyesinde çalışabileceği; çağrılabilir API ve pageable bellek buna bağlıdır.

Kullanıcı modu C++ RAII bilgisi yararlıdır, fakat kernel ortamında standart kütüphane/exception/RTTI desteğini varsayamazsın. WDK şablonu, WDF kuralları ve hedefin desteklediği dil alt kümesini izle.

## IOCTL güvenlik sınırıdır

Kullanıcı modundan gelen her buffer, boyut, komut ve embedded değer güvenilmeyen girdidir:

- Minimum ve maksimum boyutu doğrula.
- Aritmetik taşmayı işlemden önce kontrol et.
- Yalnız gerekli IOCTL'ları ve işlemleri sun.
- Device object erişimini güvenlik tanımıyla sınırla.
- Keyfî kernel/fiziksel bellek okuma-yazma gibi tehlikeli yetenekler tasarlama.
- METHOD türü ve buffer erişim modelini anlayıp framework yardımcılarını kullan.

## Güvenli laboratuvar

1. Geliştirme hostu ile test hedefini ayır; hedef bir sanal makine olabilir.
2. VM snapshot al ve önemli kişisel veri tutma.
3. Microsoft'un güncel sayfasından desteklenen Visual Studio, SDK ve WDK eşleşmesini doğrula.
4. Test makinesini resmî provisioning adımlarıyla hazırla.
5. WinDbg ve sembol yolunu kur.
6. Yalnız resmî KMDF şablon/örneğini derle, deploy et ve breakpoint gözlemle.
7. Driver Verifier'ı yalnız test hedefinde, kurtarma planıyla kullan.
8. Üretim makinesine test imzalı deneme sürücüsü kurma.

Microsoft'un güncel WDK sayfası, SDK ve WDK build numaralarının eşleşmesini ister; kurulumdan önce belgeyi yeniden kontrol et.

## Öğrenme basamakları

1. DriverEntry ve EvtDeviceAdd akışını debugger ile izle.
2. Framework nesne yaşamını ve cleanup callbacklerini öğren.
3. Kuyruk ve basit echo isteğinde buffer doğrulama yap.
4. Cancellation, timeout ve yarış durumlarını test et.
5. PnP/power state geçişlerini öğren.
6. Static Driver Verifier/Code Analysis, Driver Verifier ve testleri çalıştır.
7. INF, imzalama, HLK ve güvenli dağıtımı ayrı uzmanlık alanı olarak çalış.

## Sık yapılan hatalar

- Ana bilgisayarı test hedefi yapmak.
- Rastgele internet örneğini production sürücü sanmak.
- IRQL, PnP ve power yaşam döngüsünü yok saymak.
- User bufferını doğrulamadan kullanmak.
- Test imzasıyla dağıtım imzasını karıştırmak.
- Driver Verifier'ı kurtarma planı olmadan günlük sistemde açmak.

## Alıştırmalar

1. Kod yazmadan UMDF/KMDF/WDM seçim tablosu hazırla.
2. Resmî şablondaki callback akışını diyagramla.
3. Hayalî bir IOCTL için giriş boyutu, erişim yetkisi ve hata tablosu tasarla.
4. VM snapshot, kernel debugger ve geri dönüş adımlarını laboratuvar kontrol listesine yaz.

Resmî yollar:

- [Windows sürücülerine başlangıç](https://learn.microsoft.com/en-us/windows-hardware/drivers/gettingstarted/)
- [Windows Driver Frameworks](https://learn.microsoft.com/en-us/windows-hardware/drivers/wdf/)
- [WDK kurulumu ve sürüm eşleşmesi](https://learn.microsoft.com/en-us/windows-hardware/drivers/download-the-wdk)
- [KMDF şablon eğitimi](https://learn.microsoft.com/en-us/windows-hardware/drivers/gettingstarted/writing-a-kmdf-driver-based-on-a-template)
- [Sürücü güvenlik kontrol listesi](https://learn.microsoft.com/en-us/windows-hardware/drivers/driversecurity/driver-security-checklist)

Sonraki ders: [Portföy, sürümleme ve açık kaynak hazırlığı](29_PORTFOLYO_RELEASE_DOKUMANTASYON.md).
