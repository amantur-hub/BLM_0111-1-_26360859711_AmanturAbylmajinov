# BLM_0111(1)_26360859711_AmanturAbylmajinov

# Isıl Deney Simülasyonu (C)
 
Bilgisayar Mühendisliği, Algoritmalar ve Programlama, proje ödevi
 
Bir malzeme mühendisinin laboratuvarda **sekiz farklı malzeme** üzerinde **dokuz ısıl deney** yapmasını taklit eden,
yalnızca **C dili** ile yazılmış, **konsol tabanlı** bir simülasyondur. Grafik arayüz ya da harici kütüphane kullanılmaz.
 
## Özellikler
 
- Açılışta mühendisin adı soyadı ve laboratuvar sicil numarası alınır; tüm çıktılar bir **deney tutanağı** başlığı altında sunulur.
- Menüden seçilen deney, sekiz malzemenin her biri için ayrı ayrı hesaplanır ve alt alta yazdırılır.
- Her deneyin sonunda **en yüksek** ve **en düşük** sonucu veren malzeme (eşitlikte indisi küçük olan) gösterilir.
- Menüye her deneyden sonra dönülür; `0` ile çıkışta oturumda yapılan deney sayısı yazdırılır.
- SI birimleri kullanılır (kg, m, s, J, W, K); sıcaklıklar °C girilir, ΔT için 1 °C = 1 K alınır.
 
## Deneyler
 
| No | Deney | Girdiler | Çıktı | Formül |
|----|-------|----------|-------|--------|
| 1 | Isı miktarı | m, ΔT | Q (J) | Q = m·c·ΔT |
| 2 | Sıcaklık değişimi | Q, m | ΔT (°C) | ΔT = Q / (m·c) |
| 3 | Kütle ölçümü | V | m (kg) | m = ρ·V |
| 4 | Isı sığası | V | C (J/K) | C = ρ·V·c |
| 5 | Boyca uzama | L₀, ΔT | ΔL (mm), L (m) | ΔL = L₀·α·ΔT |
| 6 | Hacimce genleşme | V₀, ΔT | ΔV (cm³) | ΔV = V₀·3α·ΔT |
| 7 | Isı iletimi | A, d, T₁, T₂ | P (W) | P = k·A·(T₁−T₂) / d |
| 8 | Isıtıcı süresi | m, ΔT, P | t (s ve dk:sn) | t = m·c·ΔT / P |
| 9 | Isıl denge (kalorimetre) | m₁, T₁, m₂, T₂ | T_son (°C) | T_son = (m₁·c·T₁ + m₂·c_su·T₂) / (m₁·c + m₂·c_su) |
 
## Malzeme verileri
 
Değerler ders kitaplarındaki oda sıcaklığı yaklaşık değerleridir. Suyun özgül ısısı `c_su = 4186 J/kg·K` sabittir.
 
| İndis | Malzeme | c (J/kg·K) | ρ (kg/m³) | α (1/K) | k (W/m·K) |
|-------|---------|-----------|-----------|---------|-----------|
| 0 | Alüminyum | 900 | 2700 | 23·10⁻⁶ | 237 |
| 1 | Bakır | 385 | 8960 | 17·10⁻⁶ | 401 |
| 2 | Demir | 450 | 7870 | 12·10⁻⁶ | 80 |
| 3 | Gümüş | 235 | 10490 | 19·10⁻⁶ | 429 |
| 4 | Altın | 129 | 19300 | 14·10⁻⁶ | 318 |
| 5 | Kurşun | 128 | 11340 | 29·10⁻⁶ | 35 |
| 6 | Titanyum | 523 | 4510 | 8.6·10⁻⁶ | 22 |
| 7 | Cam | 840 | 2500 | 9·10⁻⁶ | 1.0 |

# Kodun Yapısı

src/isi_simulatoru_deney
README
.gitattributes
Rapor AvP Proje.pdf

- Malzeme bilgileri `struct` olmadan, aynı indisli **paralel dizilerde** tutulur (`malzeme`, `c`, `rho`, `alfa`, `k`).
- Dizi elemanlarına yalnızca **pointer aritmetiği** ile erişilir (`*(c + i)`); diziler ve girdiler fonksiyonlara pointer olarak gönderilir.
- Her deneyde 8 elemanlı sonuç dizisi `malloc` ile ayrılır, `NULL` kontrolü yapılır ve yazdırma bitince `free` ile serbest bırakılır.
- En yüksek / en düşük malzeme tek bir ortak fonksiyonla bulunur: `enBuyukEnKucuk(const double *sonuc, int n, int *maxI, int *minI)`.
- Negatif girilemeyecek değerler (kütle, uzunluk, alan, hacim, kalınlık, güç) üçlü operatör (`?:`) ile mutlak değere çevrilir.
- Sıfıra bölme oluşturacak girişlerde (Deney 2: m = 0, Deney 7: d = 0, Deney 8: P = 0, Deney 9: m₁ = m₂ = 0) uyarı verilir ve değer yeniden istenir.
- Menü dışı seçimde ve sayı yerine harf girilmesinde program uyarı verip yeniden sorar.

## Bilgi
 
- Hazırlayan: Amantur Abylmajinov - 26360859711
- Ders: Algoritmalar ve Programlama, Bilgisayar Mühendisliği