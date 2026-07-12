# Git LFS Rehberi

C++ kaynak ve Markdown dersleri normal Git ile rahatça tutulur. Unreal `.uasset`/`.umap`, Blender `.blend`, FBX, yüksek çözünürlüklü texture ve ses dosyaları büyük binary dosyalardır; repository geçmişini hızla büyütebilir.

## Ne zaman LFS?

Gerçek binary eğitim asset'leri eklemeye başladığında Git LFS veya büyük Unreal ekiplerinde Perforce gibi bir çözüm değerlendir. Yalnız birkaç küçük görsel için LFS şart olmayabilir.

## Örnek kurulum

Git LFS kurulduktan sonra repository içinde:

    git lfs install
    git lfs track "*.uasset"
    git lfs track "*.umap"
    git lfs track "*.blend"
    git lfs track "*.fbx"
    git lfs track "*.wav"

Bu komutlar `.gitattributes` dosyasını günceller. Sonucu incelemeden commit etme.

## Önemli

- LFS'i dosyaları commit etmeden önce yapılandır.
- Marketplace asset'ini LFS kullanmak yeniden dağıtım hakkı vermez.
- GitHub LFS depolama ve bant genişliği sınırlarını güncel GitHub belgelerinden kontrol et.
- DerivedDataCache, Binaries, Intermediate ve Saved klasörleri LFS'e değil `.gitignore` içine aittir.

