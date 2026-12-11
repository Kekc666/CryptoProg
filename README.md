# CryptoProg — Практическое задание 4

**Ссылка на репозиторий:** https://github.com/Kekc666/CryptoProg

## Описание работы
Реализованы программы на C++ с использованием библиотеки Crypto++:
- `hash/` — вычисление SHA-256 файла (вывод в hex).
- `cipher/` — шифрование/расшифрование файла (AES-256, режим CBC).

## Сборка и запуск
### Хеширование
cd hash
make
./hash_app <filename>

### Шифрование
cd cipher
make
./cipher_app enc <input> <output> <password>
./cipher_app dec <input> <output> <password>
