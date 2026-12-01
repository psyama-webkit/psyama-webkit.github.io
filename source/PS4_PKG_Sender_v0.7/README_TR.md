# PS4 PKG Sender — HTTP kaynak prototipi (v0.7)
ArabPixel PS4-Websrv (MIT) temel alınmıştır. Orijinal WebKitty ve PS4-Websrv arşivleri değiştirilmemiştir. Bu ayrı prototipte dosya yöneticisi, payload yükleme arayüzü, genel dosya okuma ve kapatma uç noktaları yoktur.

## Durum
- PS4 hedefi: /data/pkg/, HTTP portu 8080. Yerel ağda PS4 IP adresi ile paneli açma hedeflenir. Panel ve yükleme aynı HTTP origin'inde çalışır; dış HTTPS sitesinden konsola doğrudan XHR yapılmaz.
- Yalnızca .pkg uzantılı, Latin karakterli güvenli adlar kabul edilir; içerik gerçek PKG olarak doğrulanmaz. Aktarım sırasında hedef dizinde tek .part dosyası açılır, normal başarısızlıkta silinir, tamamlandığında boyut kontrolü sonrası yeniden adlandırılır. Ani kapanmada .part kalabilir. Sunucuda ikinci bir PKG kopyası tutulmaz. Tek eşzamanlı yükleme. Başka süreçlerin eşzamanlı dosya değiştirmesi test edilmedi.
- Host ve Origin kontrolleri tarayıcı kaynaklı çapraz site isteklerini kısıtlar; kullanıcı kimlik doğrulaması DEĞİLDİR. Yalnızca kendi cihazında ve güvenilir yerel ağda test edilmelidir; internete açılmamalıdır. HTTP şifresizdir.
- Linux testinde aynı HTTP işleyici derlendi; test-pkg geçici dizini kullanıldı. SHA-256 karşılaştırması yalnızca testte yapıldı; cihazda aktarım sonunda boyut doğrulaması var.
- PS4 SDK derlemesi ve gerçek cihaz testi YAPILMADI. Bu bir BIN/ELF değildir. Otomatik WebKitty entegrasyonu ve hosting yapılmadı. Firmware 9.00+ ve GoldHEN 2.4b18.xx+ hedef olup doğrulanmış uyumluluk değildir. Tarayıcı arayüzü gerçek cihazlarda denenmedi.

## Test (Linux, Python 3, C derleyici)
`python3 tests/test.py` — yerel 127.0.0.1:18080 kullanılır.

## PS4 derleme önkoşulu
Orijinal Makefile Scene-Collective/ps4-payload-sdk ve PS4SDK ortam değişkenini, libPS4, gcc, objcopy ve (HTML değişirse) xxd gerektirir. https://github.com/Scene-Collective/ps4-payload-sdk
SDK arşivi bu ortamda yok, GitHub'a bağlantı DNS hatası nedeniyle başarısız oldu. PS4 derlemesi doğrulanmadan konsola yükleme yapılmamalı.

## Lisans
Orijinal MIT lisansı LICENSE içinde korunmuştur. README.md orijinal üst projenin açıklamasıdır; bu prototipin kullanım durumu için README_TR.md geçerlidir.
