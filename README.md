[README.md](https://github.com/user-attachments/files/36392021/README.md)

# AVP - Isıl Laboratuvar Simülasyonu

## Projenin Amacı

Bu proje, C programlama dili kullanılarak hazırlanmış bir ısıl laboratuvar simülasyonudur. Program, kullanıcının girdiği değerler üzerinden farklı malzemelerin fiziksel özelliklerine göre hesaplamalar yapar ve sonuçları karşılaştırır.

## Projenin Özellikleri

- 8 farklı malzeme ve 9 farklı deney bulunmaktadır.
- Kullanıcıdan mühendis adı, soyadı ve laboratuvar sicil numarası alınır.
- Deney sonuçları birimleriyle birlikte ekrana yazdırılır.
- En yüksek ve en düşük sonuçlar gösterilir.
- Hatalı sayı ve menü girişleri kontrol edilir.
- Program sonunda tamamlanan deney sayısı gösterilir.

## Kullanılan Malzemeler

Alüminyum, bakır, demir, gümüş, altın, kurşun, titanyum ve cam.

## Deneyler

| No | Deney | Kullanılan formül |
|---|---|---|
| 1 | Isı miktarı | Q = m × c × ΔT |
| 2 | Sıcaklık değişimi | ΔT = Q / (m × c) |
| 3 | Kütle ölçümü | m = ρ × V |
| 4 | Isı sığası | C = ρ × V × c |
| 5 | Boyca uzama | ΔL = L × α × ΔT |
| 6 | Hacimce genleşme | ΔV = V × 3α × ΔT |
| 7 | Isı iletimi | P = k × A × (T1 − T2) / d |
| 8 | Isıtıcı süresi | t = m × c × ΔT / P |
| 9 | Isıl denge | Tson = (m1 × c × T1 + m2 × csu × T2) / (m1 × c + m2 × csu) |

Hesaplamalarda malzeme özellikleri sabit kabul edilmiştir. Isıl denge hesabında çevreye ısı kaybı olmadığı varsayılmıştır. Sonuçlar ideal koşullardaki teorik değerlerdir.

## Kullanılan Programlama Yapıları

- Diziler ve pointer (işaretçi) kullanımı
- Fonksiyonlar
- `for`, `while` ve `do-while` döngüleri
- `if-else` ve `switch-case` kontrol yapıları
- `malloc` ve `free` ile dinamik bellek yönetimi
- `stdio.h`, `stdlib.h` ve `math.h` kütüphaneleri

## Programın Çalıştırılması

GCC derleyicisi bulunan bir bilgisayarda terminal üzerinden kaynak kodun bulunduğu klasöre gidilir ve aşağıdaki komut çalıştırılır:

```bash
gcc main.c -o main -lm
```

macOS veya Linux üzerinde programı başlatmak için:

```bash
./main
```

Windows üzerinde PowerShell kullanılıyorsa:

```powershell
.\main.exe
```

Program açıldıktan sonra mühendis bilgileri girilir. Menüden 1 ile 9 arasında bir deney seçilir ve istenen değerler girilir. Sonuçlar incelendikten sonra başka bir deney seçilebilir. Programdan çıkmak için 0 girilir.

## Proje Dosyaları

- `main.c`: Simülasyonun C kaynak kodu.
- `README.md`: Projenin açıklaması ve çalıştırma bilgileri.

## Kaynakça ve Yararlanılan Destek

### Akademik başvuru kaynakları

1. Serway, R. A. ve Jewett, J. W. (2019). *Physics for Scientists and Engineers* (10. baskı). Cengage Learning.
   - İlgili konular: sıcaklık, ısıl genleşme, özgül ısı, kalorimetri, ısıl denge ve ısı iletimi.
   - Projeyle ilişkisi: ısı miktarı, sıcaklık değişimi, ısı sığası, genleşme, ısı iletimi ve ısıl denge deneylerinin teorik temelleri.
   - [Yayınevi ve kitap bilgileri](https://www.cengage.com/c/physics-for-scientists-and-engineers-10e-serway-jewett/9781337553278)

2. Deitel, P. ve Deitel, H. (2022). *C How to Program* (9. baskı). Pearson.
   - İlgili konular: kontrol yapıları, fonksiyonlar, diziler, pointer ve dinamik bellek yönetimi.
   - Projeyle ilişkisi: deney menüsündeki döngüler ve seçim yapıları, fonksiyonlara adres ile veri aktarımı, pointer aritmetiği, malloc ve free kullanımı.
   - [Yayınevi ve kitap bilgileri](https://www.pearson.com/en-us/subject-catalog/p/c-how-to-program/P200000003460/9780136921783)

### Yapay zekâ desteği

- **OpenAI — ChatGPT:** C kodunun geliştirilmesi ve fonksiyonların düzenlenmesinde destek. https://chatgpt.com/
- **Anthropic — Claude:** Projeyle ilgili yapay zekâ destek kaynağı. Güncel model bilgisi: Claude Fable 5.2 (9 Kasım 2026). https://claude.ai/ — [Model duyurusu](https://www.anthropic.com/claude-fable-and-mythos-5-2)
