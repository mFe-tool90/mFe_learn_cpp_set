# Unreal C++ Örnekleri

Bu dosyalar Unreal Engine proje sınıfı örnekleridir; normal g++/cl ile tek başına derlenmez. Unreal Build Tool, Unreal Header Tool ve proje module'ü gerekir.

## Kullanmadan önce

1. Unreal'da C++ proje oluştur.
2. YOURPROJECT_API ifadesini projenin ürettiği API macro'suyla değiştir. Örneğin proje adı OyunAkademisi ise OYUNAKADEMISI_API olabilir; kendi oluşturulan sınıf header'ına bak.
3. Dosyaları Source/ProjeAdi içine uygun Public/Private düzeniyle ekle.
4. Character örneği için Build.cs PrivateDependencyModuleNames listesine EnhancedInput ekle.
5. Editor kapalıyken project files regenerate ve tam build yap.
6. C++ sınıflarından Blueprint child oluşturup mesh, input action ve mapping context asset'lerini editor'de ata.

## Sıra

1. AcademyHealthComponent
2. AcademyCollectible
3. AcademyGameState
4. AcademyCharacter

## Öğretim amacı

Kodlar nihai üretim sistemi değildir. Authority, validation, save, prediction, error handling, accessibility ve automated tests proje gereksinimine göre genişletilmelidir.

