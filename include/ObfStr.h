#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace Obf {

template <std::size_t N, std::uint8_t Key>
class ObfString {
public:
    constexpr ObfString(const char (&str)[N]) : data_{} {
        for (std::size_t i = 0; i < N; ++i) {
            data_[i] = static_cast<char>(str[i] ^ static_cast<char>(Key + (i * 13u)));
        }
    }

    class Decrypted {
    public:
        explicit Decrypted(const std::array<char, N>& enc) : buf_{} {
            for (std::size_t i = 0; i < N; ++i) {
                buf_[i] = static_cast<char>(enc[i] ^ static_cast<char>(Key + (i * 13u)));
            }
        }
        ~Decrypted() {
            volatile char* p = buf_.data();
            for (std::size_t i = 0; i < N; ++i) {
                p[i] = 0;
            }
        }
        const char* c_str() const { return buf_.data(); }
        operator const char*() const { return buf_.data(); }

    private:
        std::array<char, N> buf_;
    };

    Decrypted decrypt() const { return Decrypted(data_); }

private:
    std::array<char, N> data_;
};

} // namespace Obf

#define OBF_STR(str)                                                                               \
    ([]() {                                                                                        \
        constexpr ::Obf::ObfString<sizeof(str), static_cast<std::uint8_t>(__LINE__ ^ 0xA7u)>       \
            enc(str);                                                                              \
        return enc.decrypt();                                                                      \
    }())
