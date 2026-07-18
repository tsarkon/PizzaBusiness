#ifndef _JS_INI_WORK_H
#define _JS_INI_WORK_H

#include <fstream>
#include <string>
#include <string_view>
#include <optional>

class CIniFile
{
public:
	CIniFile(std::string_view filename) : m_Filename(filename) {}

public:
	double GetDouble(std::string_view section_name, std::string_view key_name, double default_double);
	unsigned int GetInteger(std::string_view section_name, std::string_view key_name, unsigned int default_int);
	
	std::string GetString(std::string_view section_name, std::string_view key_name, std::string_view default_string);
	unsigned int GetString(std::string_view section_name, std::string_view key_name, std::string_view default_string,
						   char* returned_string, unsigned int rs_size);
	bool IsFileValid();

private:
	bool MoveToSection(std::ifstream &infile, std::string_view section_name);
	std::optional<std::string> GetKeyString(std::ifstream &infile, std::string_view key_name);

private:
	std::string m_Filename;
};

#endif