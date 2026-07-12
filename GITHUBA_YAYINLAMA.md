# GitHub'a Yayınlama

## 1. Son kontrol

- Parola, token, kişisel veri veya lisanssız asset olmadığını doğrula.
- `LICENSE` seç ve ekle.
- README içindeki sürüm/iletişim bilgilerini güncelle.
- Büyük `.zip`, build çıktısı ve Unreal geçici klasörlerini repoya ekleme.

## 2. Yerel Git deposu

PowerShell'de bu klasöre geç:

    cd "$HOME\Desktop\C++ Çalışma"
    git init
    git status
    git add .
    git commit -m "docs: Türkçe C++ Unreal ve modelleme akademisini ekle"

Git kullanıcı adı/e-posta ayarlı değilse Git'in verdiği yönergeyi uygula.

## 3. GitHub repository

GitHub'da boş repository oluştur. README, `.gitignore` veya license'ı web tarafında tekrar üretme; yerelde mevcut dosyalarla çakışmasın.

GitHub'ın gösterdiği adresle:

    git branch -M main
    git remote add origin https://github.com/KULLANICI/REPO.git
    git push -u origin main

## 4. ZIP dosyası

`C++ Çalışma.zip` repository içine eklenmemelidir. İstersen belirli sürümlerde GitHub Releases bölümüne ayrıca yükle.

## 5. Sonraki güncellemeler

    git status
    git add .
    git commit -m "docs: yeni C++ dersi ekle"
    git push

Push öncesi `git diff --staged` ile hangi dosyaların gönderileceğini kontrol et.
