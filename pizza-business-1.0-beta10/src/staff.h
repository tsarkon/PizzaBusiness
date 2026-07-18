#ifndef _JS_STAFF_H
#define _JS_STAFF_H

#include <vector>
#include <fstream>
#include <string>
#include <string_view>
#include <algorithm>
#include "list.h"

using namespace ListH;

enum Emp_Title { TITLE_UNEMPLOYED, TITLE_WAITER, TITLE_CHEF, TITLE_MANAGER, TITLE_IRRELEVANT };

class SimChair;
class CRestaurant;

#define PIZZAS_COOKED    0
#define PIZZAS_ORDERED   10
#define PIZZAS_SERVED    11
#define STAFF_HIRE       20
#define STAFF_FIRE       22
#define INGRED_EMPTY     23

#define INDEX_STATS_TOTALS  0
#define INDEX_STATS_CURRENT 7

const short employee_stats_count = 8;

class CChef
{
public:
	CChef() = default;
	virtual ~CChef() = default;

	virtual void LoadFromFile(std::ifstream &infile) {
		infile.read(reinterpret_cast<char*>(&stats[0]), sizeof(tagSTATS) * employee_stats_count);
	}
	virtual void SaveToFile(std::ofstream &outfile) {
		outfile.write(reinterpret_cast<const char*>(&stats[0]), sizeof(tagSTATS) * employee_stats_count);
	}

public:
	virtual bool ClearStatistics();
	virtual unsigned int GetStats(int id, int index);
	virtual bool SetStats(int id, unsigned int statistic, int index);
	virtual void ShiftStats();
	
private:
	struct tagSTATS {
		unsigned int pizzas_cooked = 0;
	} stats[employee_stats_count];
};

class CWaiter
{
public:
	CWaiter() = default;
	virtual ~CWaiter() = default;

	virtual void LoadFromFile(std::ifstream &infile) {
		infile.read(reinterpret_cast<char*>(&stats[0]), sizeof(tagSTATS) * employee_stats_count);
	}
	virtual void SaveToFile(std::ofstream &outfile) {
		outfile.write(reinterpret_cast<const char*>(&stats[0]), sizeof(tagSTATS) * employee_stats_count);
	}

public:
	virtual bool ClearStatistics();
	virtual unsigned int GetStats(int id, int index);
	virtual bool SetStats(int id, unsigned int statistic, int index);
	virtual void ShiftStats();

private:
	struct tagSTATS {
		unsigned int pizzas_ordered = 0;
		unsigned int pizzas_served = 0;
	} stats[employee_stats_count];
};

class CManager
{
public:
	CManager() = default;
	virtual ~CManager() = default;

	virtual void LoadFromFile(std::ifstream &infile) {}
	virtual void SaveToFile(std::ofstream &outfile) {}

public:
	virtual bool ClearStatistics() { return true; }
	virtual unsigned int GetStats(int id, int index) { return 0; }
	virtual bool SetStats(int id, unsigned int statistic, int index) { return true; }
	virtual void ShiftStats() {}
};

class CEmployee : public CManager, public CWaiter, public CChef
{
public:
	CEmployee();
	virtual ~CEmployee() override = default;

	short GetAge() const { return m_Data.iAge; }
	void SetAge(short age) { m_Data.iAge = age; }

	int GetCompetency() const { return m_Data.iCompetency; }
	void SetCompetency(int competency) { m_Data.iCompetency = competency; }

	unsigned int GetDaysEmployed() const { return m_Data.iDays_employed; }
	void SetDaysEmployeed(unsigned int num_days) { m_Data.iDays_employed = num_days; }

	void GetDescription(char *buffer) const { 
		if (buffer) {
			std::copy(std::begin(m_Data.strDescription), std::end(m_Data.strDescription), buffer);
			buffer[sizeof(m_Data.strDescription) - 1] = '\0';
		}
	}
	void SetDescription(std::string_view desc) { 
		size_t len = std::min(desc.size(), sizeof(m_Data.strDescription) - 1);
		std::copy(desc.begin(), desc.begin() + len, m_Data.strDescription);
		m_Data.strDescription[len] = '\0';
	}

	std::string_view GetName() const { return m_Data.strName; }
	void SetName(std::string_view name) { 
		size_t len = std::min(name.size(), sizeof(m_Data.strName) - 1);
		std::copy(name.begin(), name.begin() + len, m_Data.strName);
		m_Data.strName[len] = '\0';
	}

	float GetSalary() const { return m_Data.fSalary; }
	void SetSalary(float salary) { m_Data.fSalary = salary; }

	bool ClearStatistics() override;
	unsigned int GetStatistic(int id, int index = INDEX_STATS_CURRENT);
	bool SetStatistic(int id, unsigned int statistic, int index = INDEX_STATS_CURRENT);

	Emp_Title GetTitle() const { return m_Data.Title; }
	void SetTitle(Emp_Title title) { m_Data.Title = title; }

	void ShiftStats() override;
	void LoadFromFile(std::ifstream &infile) override;
	void SaveToFile(std::ofstream &outfile) override;

public:
	CRestaurant *m_EmployedAt;

protected:
	// Raw safe aggregate layout for backwards compatibility with infile binary streams
	struct {
		char strName[32] = {0};
		char strDescription[256] = {0};
		Emp_Title Title = TITLE_UNEMPLOYED;
		float fSalary = 0.0f;
		int iCompetency = 0;
		unsigned int iDays_employed = 0;
		short iAge = 0;
	} m_Data;
};

#endif // _JS_STAFF_H