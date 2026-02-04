#include <iostream>
#include <iomanip>
#include <string>
#include <format>
#include <array>
#include <vector>
#include <cstdint>
#include <cstddef>

std::array<std::uint32_t, 5> RipeMD160(
	const std::vector<std::uint8_t>&
) noexcept;

int main()
{
	std::string input;

	do
	{
		std::cout << "> ";
		std::getline(std::cin, input);

		if (!input.empty())
		{
			std::vector<std::uint8_t>
				inputBytes(input.size(), 0);

			for (std::size_t i = 0; i < input.size();
				++i)
				inputBytes[i] = std::uint8_t(input[i]);

			const auto outputBytes = RipeMD160(inputBytes);
			std::cout << "> ";
			for (std::uint32_t dWord : outputBytes)
				std::cout << std::hex << std::setw(8)
				<< std::setfill('0') << dWord;

			std::cout << "\n\n";
		}
	} while (!input.empty());
}