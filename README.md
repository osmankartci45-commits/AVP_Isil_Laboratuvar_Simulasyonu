

# Isıl Laboratuvar Simülasyonu

Algoritmalar ve Programlama proje ödevi için C dilinde hazırlanmış konsol tabanlı örnek uygulama. Sekiz malzeme üzerinde dokuz ısıl deney gerçekleştirir.

## Derleme ve çalıştırma

```sh
gcc -std=c11 -Wall -Wextra main.c -lm -o laboratuvar
./laboratuvar
```

Windows üzerinde GCC ile `laboratuvar.exe` olarak derlenebilir. Ondalık sayılarda nokta kullanılır.

## Deneyler

1. Isı miktarı
2. Sıcaklık değişimi
3. Kütle ölçümü
4. Isı sığası
5. Boyca uzama
6. Hacimce genleşme
7. Isı iletimi
8. Isıtıcı süresi
9. Isıl denge

Her deney ayrı fonksiyondadır. Malzeme verileri paralel dizilerde tutulur. Sonuç belleği malloc ile ayrılır, pointer aritmetiği ile doldurulur ve free ile bırakılır. En büyük ve küçük sonuç ortak fonksiyonla hesaplanır. Menüde 0 ile çıkılır.

## Dosyalar
- `main.c`: kaynak kod

## Kaynaklar
- Bursa Teknik Üniversitesi
- Youtube
- ChatGPT (OpenAI) – Kod desteği, proje adımlarının ve hesaplamaların kontrol edilmesi.
- Claude (Anthropic) – Proje adımlarının ve kodun kontrol edilmesi.
