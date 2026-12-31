#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <regex>
#include <set>
#include <string>

namespace
{
	[[nodiscard]] std::string Read(const std::filesystem::path& a_path)
	{
		std::ifstream file{ a_path, std::ios::binary };
		return { std::istreambuf_iterator<char>{ file }, std::istreambuf_iterator<char>{} };
	}

	[[nodiscard]] std::set<std::string> Matches(const std::string& a_text, const std::regex& a_pattern)
	{
		std::set<std::string> found;
		for (std::sregex_iterator match{ a_text.begin(), a_text.end(), a_pattern }, end; match != end; ++match)
			found.insert((*match)[1]);
		return found;
	}
}

// the host draws a key that has no translation as the raw key
int main()
{
	const auto translated = Matches(
		Read("data/Interface/Translations/dearmodding.richpresence_en.txt"),
		std::regex{ R"((\$RichPresence_\w+)\t[^\r\n]+)" });

	std::set<std::string> required;
	for (const auto& entry : std::filesystem::directory_iterator{ "src/Host" })
		required.merge(Matches(Read(entry.path()), std::regex{ R"re("(\$RichPresence_\w*[A-Za-z])")re" }));
	const auto hostKeys = required.size();

	// a setting's keys derive from its TOML key
	const auto settings = Matches(Read("data/F4SE/Plugins/Fallout4RichPresence.toml"), std::regex{ R"((?:^|\n)(\w+) = )" });
	for (const auto& setting : settings)
	{
		required.insert("$RichPresence_Setting_" + setting);
		required.insert("$RichPresence_Setting_" + setting + "_Help");
	}

	bool passed = hostKeys != 0 && !settings.empty();
	if (!passed)
		std::cerr << "FAIL no keys found; run from the repository root\n";
	for (const auto& key : required)
	{
		if (!translated.contains(key))
		{
			std::cerr << "FAIL no English text for " << key << '\n';
			passed = false;
		}
	}
	for (const auto& key : translated)
	{
		if (!required.contains(key))
		{
			std::cerr << "FAIL nothing uses " << key << '\n';
			passed = false;
		}
	}

	if (passed)
		std::cout << "ALL TESTS PASSED\n";
	return passed ? 0 : 1;
}
