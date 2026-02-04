#include <array>
#include <vector>
#include <functional>
#include <cstdint>
#include <cstddef>

static std::uint32_t concat(std::uint8_t byte1,
	std::uint8_t byte2, std::uint8_t byte3,
	std::uint8_t byte4) noexcept
{
	return
		(static_cast<std::uint32_t>(byte1) << 24)
		| (static_cast<std::uint32_t>(byte2) << 16)
		| (static_cast<std::uint32_t>(byte3) << 8)
		| byte4;
}

static std::uint32_t rotl(std::uint32_t x,
	int count) noexcept
{
	count %= 32;
	return (x << count)
		| (x >> (32 - count));
}

std::array<std::uint32_t, 5> RipeMD160(
	const std::vector<std::uint8_t>&
	inputBytes
) noexcept
{
	const std::size_t ArraySize = inputBytes.size();
	const std::size_t BinarySize = ArraySize * 8;
	const std::size_t pBinarySize = [BinarySize]() {
		std::size_t size = BinarySize + 1;
		while (size % 512 != 448)
			++size;
		size += 64;
		return size;
	}();

	std::vector<std::uint8_t> preprocessedBytes(
		pBinarySize / 8, 0);

	for (std::size_t i = 0; i < ArraySize; ++i)
		preprocessedBytes[i] = inputBytes[i];

	preprocessedBytes[ArraySize] = 128;
	for (int i = 0; i < 8; ++i)
		preprocessedBytes[pBinarySize / 8 - (8 - i)]
		= static_cast<std::uint8_t>(BinarySize >> (8 * i));

	std::uint32_t
		A = 0x67452301,
		B = 0xEFCDAB89,
		C = 0x98BADCFE,
		D = 0x10325476,
		E = 0xC3D2E1F0;

	std::uint32_t
		aLeft = A,
		bLeft = B,
		cLeft = C,
		dLeft = D,
		eLeft = E;

	std::uint32_t
		aRight = A,
		bRight = B,
		cRight = C,
		dRight = D,
		eRight = E;

	auto f1 = [](std::uint32_t x, std::uint32_t y,
		std::uint32_t z) { return x ^ y ^ z; };

	auto f2 = [](std::uint32_t x, std::uint32_t y,
		std::uint32_t z) { return (x & y) | ((~x) & z); };

	auto f3 = [](std::uint32_t x, std::uint32_t y,
		std::uint32_t z) { return (x | (~y)) ^ z; };

	auto f4 = [](std::uint32_t x, std::uint32_t y,
		std::uint32_t z) { return (x & z) | (y & (~z)); };

	auto f5 = [](std::uint32_t x, std::uint32_t y,
		std::uint32_t z) { return x ^ (y | (~z)); };

	using func_type = std::function < std::uint32_t(
		std::uint32_t, std::uint32_t, std::uint32_t)>;

	const std::array<func_type, 5>
		leftFuncs{ f1, f2, f3, f4, f5 },
		rightFuncs{ f5, f4, f3, f2, f1 };

	const std::array<std::uint32_t, 5>
		leftK{ 0x00000000, 0x5A827999, 0x6ED9EBA1, 0x8F1BBCDC, 0xA953FD4E },
		rightK{ 0x50A28BE6, 0x5C4DD124, 0x6D703EF3, 0x7A6D76E9, 0x00000000 };

	const std::array<int, 80> sL{
		11, 14, 15, 12, 5, 8, 7, 9, 11, 13, 14, 15, 6, 7, 9, 8,
		7, 6, 8, 13, 11, 9, 7, 15, 7, 12, 15, 9, 11, 7, 13, 12,
		11, 13, 6, 7, 14, 9, 13, 15, 14, 8, 13, 6, 5, 12, 7, 5,
		11, 12, 14, 15, 14, 15, 9, 8, 9, 14, 5, 6, 8, 6, 5, 12,
		9, 15, 5, 11, 6, 8, 13, 12, 5, 12, 13, 14, 11, 8, 5, 6
	};

	const std::array<int, 80> sR{
		8, 9, 9, 11, 13, 15, 15, 5, 7, 7, 8, 11, 14, 14, 12, 6,
		9, 13, 15, 7, 12, 8, 9, 11, 7, 7, 12, 7, 6, 15, 13, 11,
		9, 7, 15, 11, 8, 6, 6, 14, 12, 13, 5, 14, 13, 13, 7, 5,
		15, 5, 8, 11, 14, 14, 6, 14, 6, 9, 12, 9, 12, 5, 15, 8,
		8, 5, 12, 9, 12, 5, 14, 6, 8, 13, 6, 5, 15, 13, 11, 11
	};

	const std::array<int, 80> rL{
		0, 1, 2, 3, 4, 5, 6, 7, 8, 9,10,11,12,13,14,15,
		7, 4,13, 1,10, 6,15, 3,12, 0, 9, 5, 2,14,11, 8,
		3,10,14, 4, 9,15, 8, 1, 2, 7, 0, 6,13,11, 5,12,
		1, 9,11,10, 0, 8,12, 4,13, 3, 7,15,14, 5, 6, 2,
		4, 0, 5, 9, 7,12, 2,10,14, 1, 3, 8,11, 6,15,13
	};

	const std::array<int, 80> rR{
		5,14, 7, 0, 9, 2,11, 4,13, 6,15, 8, 1,10, 3,12,
		6,11, 3, 7, 0,13, 5,10,14,15, 8,12, 4, 9, 1, 2,
		15, 5, 1, 3, 7,14, 6, 9,11, 8,12, 2,10, 0, 4,13,
		8, 6, 4, 1, 3,11,15, 0, 5,12, 2,13, 9, 7,10,14,
		12,15,10, 4, 1, 5, 8, 7, 6, 2,13,14, 0, 3, 9,11
	};

	for (std::size_t pIndex = 0; pIndex < pBinarySize;
		pIndex += 512)
	{
		const std::size_t offset = pIndex / 8;
		std::array<std::uint32_t, 16> W{};

		for (int i = 0; i < 16; ++i)
			W[i] = concat(
				preprocessedBytes[offset + i * 4 + 3],
				preprocessedBytes[offset + i * 4 + 2],
				preprocessedBytes[offset + i * 4 + 1],
				preprocessedBytes[offset + i * 4]
			);

		aLeft = A;
		bLeft = B;
		cLeft = C;
		dLeft = D;
		eLeft = E;

		aRight = A;
		bRight = B;
		cRight = C;
		dRight = D;
		eRight = E;

		for (int round = 0; round < 80; ++round)
		{
			const std::uint32_t tempLeft
				= rotl(
					aLeft
					+ leftFuncs[round / 16](bLeft,
						cLeft, dLeft)
					+ W[rL[round]]
					+ leftK[round / 16],
					sL[round]
				) + eLeft;

			aLeft = eLeft;
			eLeft = dLeft;
			dLeft = rotl(cLeft, 10);
			cLeft = bLeft;
			bLeft = tempLeft;

			const std::uint32_t tempRight
				= rotl(
					aRight
					+ rightFuncs[round / 16](bRight,
						cRight, dRight)
					+ W[rR[round]]
					+ rightK[round / 16],
					sR[round]
				) + eRight;

			aRight = eRight;
			eRight = dRight;
			dRight = rotl(cRight, 10);
			cRight = bRight;
			bRight = tempRight;
		}
		
		const std::uint32_t temp
			= B + cLeft + dRight;
		B = C + dLeft + eRight;
		C = D + eLeft + aRight;
		D = E + aLeft + bRight;
		E = A + bLeft + cRight;
		A = temp;
	}

	std::array<std::uint32_t, 5> output{
		A, B, C, D, E };
	for (std::uint32_t& u32Ref : output)
		u32Ref
		= ((u32Ref & 0xFF) << 24)
		| ((u32Ref & 0xFF00) << 8)
		| ((u32Ref & 0xFF0000) >> 8)
		| ((u32Ref & 0xFF000000) >> 24);

	return output;
}