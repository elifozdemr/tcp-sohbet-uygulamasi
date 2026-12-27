# TCP Sohbet Uygulaması

C dilinde TCP socket kullanılarak geliştirilen, sunucu ve istemci arasında karşılıklı mesajlaşmayı sağlayan bir uygulamadır.

## Özellikler

- Socket oluşturma
- IP adresi ve port belirleme
- Bağlantı kurma ve kabul etme
- Karşılıklı mesaj gönderme ve alma
- Bağlantı kontrolü ve hata yönetimi
- Socket bağlantılarını kapatma

## Kullanılan Teknolojiler

- C programlama dili
- TCP/IP
- Socket programlama

## Proje Dosyaları

- `server.c`: Sunucu kodu
- `client.c`: İstemci kodu

## Kullanım

1. Öncelikle sunucu programı çalıştırılır.
2. Sunucu açıkken istemci programı çalıştırılır.
3. 9090 portu üzerinden bağlantı kurulur.
4. İstemci ve sunucu sırayla mesaj göndererek iletişim kurar.

Uygulama aynı bilgisayar üzerinde localhost kullanılarak çalışmaktadır.
