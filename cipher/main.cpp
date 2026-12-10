#include <cryptopp/files.h>
#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
#include <cryptopp/aes.h>
#include <cryptopp/modes.h>
#include <cryptopp/filters.h>
#include <cryptopp/osrng.h>
#include <cryptopp/sha.h>

using namespace CryptoPP;

SecByteBlock DeriveKey(const std::string& password) {
    SecByteBlock key(SHA256::DIGESTSIZE);
    SHA256().CalculateDigest(key, (const byte*)password.data(), password.size());
    return key;
}

void EncryptFile(const std::string& in, const std::string& out, const std::string& password) {
    SecByteBlock key = DeriveKey(password);

    AutoSeededRandomPool prng;
    byte iv[AES::BLOCKSIZE];
    prng.GenerateBlock(iv, sizeof(iv));

    std::ofstream ofs(out, std::ios::binary);
    if (!ofs) throw std::runtime_error("Не удалось открыть файл для записи");
    ofs.write((const char*)iv, sizeof(iv));

    CBC_Mode<AES>::Encryption enc;
    enc.SetKeyWithIV(key, key.size(), iv);

    FileSource fs(in.c_str(), true,
        new StreamTransformationFilter(enc,
            new FileSink(ofs)));
}

void DecryptFile(const std::string& in, const std::string& out, const std::string& password) {
    SecByteBlock key = DeriveKey(password);

    std::ifstream ifs(in, std::ios::binary);
    if (!ifs) throw std::runtime_error("Не удалось открыть файл для чтения");

    byte iv[AES::BLOCKSIZE];
    ifs.read((char*)iv, sizeof(iv));
    if (ifs.gcount() != sizeof(iv))
        throw std::runtime_error("Некорректный формат файла (нет IV)");

    CBC_Mode<AES>::Decryption dec;
    dec.SetKeyWithIV(key, key.size(), iv);

    FileSource fs(ifs, true,
        new StreamTransformationFilter(dec,
            new FileSink(out.c_str())));
}

int main(int argc, char* argv[]) {
    if (argc != 5) {
        std::cerr << "Usage:\n"
                  << "  " << argv[0] << " enc <input> <output> <password>\n"
                  << "  " << argv[0] << " dec <input> <output> <password>\n";
        return 1;
    }
    std::string mode = argv[1];
    std::string in   = argv[2];
    std::string out  = argv[3];
    std::string pass = argv[4];

    try {
        if (mode == "enc")      EncryptFile(in, out, pass);
        else if (mode == "dec") DecryptFile(in, out, pass);
        else { std::cerr << "Неизвестный режим: " << mode << "\n"; return 1; }
        std::cout << "Готово: " << out << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
