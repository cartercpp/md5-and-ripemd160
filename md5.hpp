#pragma once

#include <array>
#include <bit>
#include <cstdint>
#include <cstddef>

constexpr std::uint32_t swap_endian(std::uint32_t dWord) noexcept
{
	return 0
		| ((dWord & 0x000000FF) << 24)
		| ((dWord & 0x0000FF00) << 8)
		| ((dWord & 0x00FF0000) >> 8)
		| ((dWord & 0xFF000000) >> 24);
}

constexpr std::array<uint32_t, 64> T = {
	0xd76aa478, 0xe8c7b756, 0x242070db, 0xc1bdceee,
	0xf57c0faf, 0x4787c62a, 0xa8304613, 0xfd469501,
	0x698098d8, 0x8b44f7af, 0xffff5bb1, 0x895cd7be,
	0x6b901122, 0xfd987193, 0xa679438e, 0x49b40821,
	0xf61e2562, 0xc040b340, 0x265e5a51, 0xe9b6c7aa,
	0xd62f105d, 0x02441453, 0xd8a1e681, 0xe7d3fbc8,
	0x21e1cde6, 0xc33707d6, 0xf4d50d87, 0x455a14ed,
	0xa9e3e905, 0xfcefa3f8, 0x676f02d9, 0x8d2a4c8a,
	0xfffa3942, 0x8771f681, 0x6d9d6122, 0xfde5380c,
	0xa4beea44, 0x4bdecfa9, 0xf6bb4b60, 0xbebfbc70,
	0x289b7ec6, 0xeaa127fa, 0xd4ef3085, 0x04881d05,
	0xd9d4d039, 0xe6db99e5, 0x1fa27cf8, 0xc4ac5665,
	0xf4292244, 0x432aff97, 0xab9423a7, 0xfc93a039,
	0x655b59c3, 0x8f0ccc92, 0xffeff47d, 0x85845dd1,
	0x6fa87e4f, 0xfe2ce6e0, 0xa3014314, 0x4e0811a1,
	0xf7537e82, 0xbd3af235, 0x2ad7d2bb, 0xeb86d391
};

constexpr std::array<std::uint8_t, 64> s = {
	// Round 1
	7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22,
	// Round 2
	5, 9, 14, 20, 5, 9, 14, 20, 5, 9, 14, 20, 5, 9, 14, 20,
	// Round 3
	4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23,
	// Round 4
	6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21
};

template <std::size_t ArraySize>
constexpr auto md5_hash_bytes(const std::array<std::uint8_t, ArraySize>& bytes) noexcept
{
	constexpr std::size_t BinarySize = ArraySize * 8;
	constexpr std::size_t pBinarySize = []() constexpr {
		std::size_t size = BinarySize + 1;
		while ((size + 64) % 512 != 0)
			++size;
		size += 64;
		return size;
	}();

	std::array<std::uint8_t, pBinarySize / 8> preprocessedBytes{};
	for (std::size_t i = 0; i < ArraySize; ++i)
		preprocessedBytes[i] = bytes[i];
	preprocessedBytes[ArraySize] = 128;
	preprocessedBytes[pBinarySize / 8 - 8] = static_cast<std::uint8_t>(BinarySize);
	preprocessedBytes[pBinarySize / 8 - 7] = static_cast<std::uint8_t>(BinarySize >> 8);
	preprocessedBytes[pBinarySize / 8 - 6] = static_cast<std::uint8_t>(BinarySize >> 16);
	preprocessedBytes[pBinarySize / 8 - 5] = static_cast<std::uint8_t>(BinarySize >> 24);
	preprocessedBytes[pBinarySize / 8 - 4] = static_cast<std::uint8_t>(BinarySize >> 32);
	preprocessedBytes[pBinarySize / 8 - 3] = static_cast<std::uint8_t>(BinarySize >> 40);
	preprocessedBytes[pBinarySize / 8 - 2] = static_cast<std::uint8_t>(BinarySize >> 48);
	preprocessedBytes[pBinarySize / 8 - 1] = static_cast<std::uint8_t>(BinarySize >> 56);

	std::uint32_t
		A = 0x67452301,
		B = 0xEFCDAB89,
		C = 0x98BADCFE,
		D = 0x10325476;

	for (std::size_t pIndex = 0; pIndex < pBinarySize; pIndex += 512)
	{
		const std::size_t offset = pIndex / 8;
		std::array<std::uint32_t, 16> W{};

		for (std::size_t i = 0; i < 16; ++i)
			W[i]
			= std::uint32_t(preprocessedBytes[offset + i * 4])
			| (std::uint32_t(preprocessedBytes[offset + i * 4 + 1]) << 8)
			| (std::uint32_t(preprocessedBytes[offset + i * 4 + 2]) << 16)
			| (std::uint32_t(preprocessedBytes[offset + i * 4 + 3]) << 24);

		std::uint32_t
			a = A,
			b = B,
			c = C,
			d = D;

		auto iFunc = [&](std::size_t i) {
			if (i < 16)
				return (b & c) | ((~b) & d);
			else if (i < 32)
				return (b & d) | (c & (~d));
			else if (i < 48)
				return b ^ c ^ d;

			return c ^ (b | (~d));
		};

		auto kFunc = [](std::size_t i) {
			if (i < 16)
				return i;
			else if (i < 32)
				return (5 * i + 1) % 16;
			else if (i < 48)
				return (3 * i + 5) % 16;

			return (7 * i) % 16;
		};

		for (std::size_t i = 0; i < 64; ++i)
		{
			a = b + std::rotl(a + iFunc(i) + W[kFunc(i)] + T[i], s[i]);
			const std::uint32_t temp = d;
			d = c;
			c = b;
			b = a;
			a = temp;
		}

		A += a;
		B += b;
		C += c;
		D += d;
	}

	return std::array<std::uint32_t, 4>{
		swap_endian(A), swap_endian(B), swap_endian(C), swap_endian(D)
	};
}