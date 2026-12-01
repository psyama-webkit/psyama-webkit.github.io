# PSYAMA WebKit v0.9.1 — tek tema test sürümü

Bu sürüm WebKitty-main.zip ve daha önce hazırlanan PSYAMA_Webkit_GitHub_Pages.zip temelinde hazırlanmıştır. WebKitty'nin AGPL-3.0 lisansı, orijinal kaynakları ve üçüncü taraf lisansları korunmuştur. PSYAMA tek seçilebilir düzendir. Default ve Compact görünüm seçenekleri ve alternatif renk seçenekleri kaldırılmıştır. Dil seçimi korunmuştur. Önbellek ekranının dahili stil dosyası korunup yeniden adlandırılmıştır.

## Değişiklikler
- Onaylanan PSYAMA görünümüne göre koyu arka plan, orijinal ekran görüntüsünden alınan logo, roket simgeli başlatma, durum paneli, PKG Sender, Araçlar ve açılır gelişmiş bölüm. Özel navigasyon ve reklam/ücretsiz metni yoktur.
- Orijinal HTML kimlikleri, mevcut olay dinleyicileri, kaynak motorları ve payload dosyaları korunmuştur. Yeni arayüz orijinal işlem metnini gösterir; başarı durumu taklit edilmez.
- PSYAMA düzeninde orijinal zorunlu ekran kaydırması devre dışıdır; alternatif düzenler kaldırılmıştır. Yeni tema, logo ve JS dosyaları firmware önbellek listelerine eklenmiştir.
- GitHub Pages alan adında eski hosta otomatik HTTP yönlendirmesi yapılmaz. Bu, HTTPS kaynaklı yerel payload yükleyici kısıtlamalarını ortadan kaldırmaz.
- PKG Sender deneysel: yerel HTTP paneline üst düzey tarayıcı navigasyonu yapar; hizmetin önceden çalışıyor olması gerekir. Orijinal deneysel payload kartını açar. Otomatik GoldHEN sonrası helper başlatma henüz eklenmemiştir. Cihazda otomatik yükleme/aktarımı doğrulanmamıştır.

## Doğrulama
- Önceki 291 dosyanın tamamı mevcut; orijinal WebKitty arşivinden yalnızca önceden kaldırılmış eski CNAME yoktur. 13 manifestteki yerel yollar sorgu dizeleri çıkarıldıktan sonra mevcut. Eski HTML kimlikleri eksiksiz ve yeni kimlik çakışması yoktur. Orijinal dış JS sıralaması korunmuştur.
- Yeni/değişen UI JS sözdizimi Node ile kontrol edildi.
- Chromium çevrimdışı testinde gerçek HTML/CSS ve yeni JS, taklit motorla masaüstü ve mobil görünümde test edildi: başlat düğmesi ve klavye, menü aç/kapat, araç sekmesi çağrısı, durum metni güncelleme, PKG paneli aç/kapat ve geçersiz genel IP reddi başarılı.
- Çalışma ortamı yerel HTTP erişimini engellediğinden tam sayfa çalışma testi yapılamadı. PS4 tarayıcısı, gerçek kırma, GoldHEN ve gerçek PKG aktarımı test edilmedi. Tasarım ekran görüntüsünü temel alır; birebir orijinal font dosyası mevcut değildir.

## GitHub Pages dağıtımı
Depo: https://github.com/psyama-webkit/psyama-webkit.github.io
ZIP'i açıp içindeki dosya ve dizinleri deponun köküne aynı yollarla yükleyin. ZIP dosyasını tek başına depoya yüklemek siteyi yayınlamaz. `.nojekyll` dosyasını koruyun. Settings > Pages > Build and deployment > Deploy from a branch > main > /(root) > Save. GitHub Pages'in yayını ve gerçek cihaz testleri ayrı adımlardır.

Kendi konsolunuzda, güvenilir yerel ağda kullanın. Deneysel HTTP hizmeti internete açılmamalıdır.

## v0.9.1 kontrolü
- Önceki tema seçimi her açılışta PSYAMA olarak sıfırlanır. Alternatif görünüm ve renk seçenekleri kaldırılmış, 13 manifest güncellenmiştir.
- Bu sürüm için statik dosya ve JS sözdizimi kontrolü yapılmıştır. Gerçek cihaz testi ve yayın henüz doğrulanmamıştır.
