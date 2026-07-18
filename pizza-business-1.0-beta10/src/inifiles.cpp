#include "inifiles.h"
#include <format>
#include <algorithm>

template <typename T>
static T ParseNumber(const std::string& str, T default_val) {
	try {
		if constexpr (std::is_floating_point_v<T>) {
			return static_cast<T>(std::stod(str));
		} else {
			return static_cast<T>(std::stoi(str));
		}
	} catch (...) {
		return default_val;
	}
}

double CIniFile::GetDouble(std::string_view section_name, std::string_view key_name, double default_double)
{
	std::ifstream infile(m_Filename);
	if (!infile.is_open()) return default_double;

	if (MoveToSection(infile, section_name)) {
		if (auto value = GetKeyString(infile, key_name)) {
			return ParseNumber<double>(*value, default_double);
		}
	}
	return default_double;
}

unsigned int CIniFile::GetInteger(std::string_view section_name, std::string_view key_name, unsigned int default_int)
{
	std::ifstream infile(m_Filename);
	if (!infile.is_open()) return default_int;

	if (MoveToSection(infile, section_name)) {
		if (auto value = GetKeyString(infile, key_name)) {
			return ParseNumber<unsigned int>(*value, default_int);
		}
	}
	return default_int;
}

std::optional<std::string> CIniFile::GetKeyString(std::ifstream &infile, std::string_view key_name)
{
	std::string line;
	while (std::getline(infile, line)) {
		if (line.empty()) continue;

		if (line.starts_with('#') || line.starts_with(';'))
			continue;

		if (line.starts_with('['))
			return std::nullopt;

		size_t delim = line.find('=');
		if (delim == std::string::npos) 
			continue;

		std::string_view current_key = std::string_view(line).substr(0, delim);
		if (current_key == key_name) {
			return line.substr(delim + 1);
		}
	}
	return std::nullopt;
}

std::string CIniFile::GetString(std::string_view section_name, std::string_view key_name, std::string_view default_string)
{
	std::ifstream infile(m_Filename);
	if (!infile.is_open()) return std::string(default_string);

	if (MoveToSection(infile, section_name)) {
		if (auto value = GetKeyString(infile, key_name)) {
			return *value;
		}
	}
	return std::string(default_string);
}

unsigned int CIniFile::GetString(std::string_view section_name, std::string_view key_name, std::string_view default_string,
							   char* returned_string, unsigned int rs_size)
{
	if (!returned_string || rs_size == 0) return 0;

	std::string result = GetString(section_name, key_name, default_string);
	size_t max_chars = std::min(result.length(), static_cast<size_t>(rs_size - 1));
	
	result.copy(returned_string, max_chars);
	returned_string[max_chars] = '\0';
	return static_cast<unsigned int>(max_chars);
}

bool CIniFile::MoveToSection(std::ifstream &infile, std::string_view section_name)
{
	std::string section = std::format("[{}]", section_name);
	std::string buffer;

	while (std::getline(infile, buffer)) {
		if (buffer.empty()) continue;
		if (buffer.starts_with(';') || buffer.starts_with('#')) continue;
		if (buffer == section) return true;
	}
	return false;
}

bool CIniFile::IsFileValid()
{
	std::ifstream infile(m_Filename);
	return infile.good();
}