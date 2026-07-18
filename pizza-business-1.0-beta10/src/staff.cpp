#include "staff.h"
#include <cstring>

/*-----------------------------------------------------------------------------------------------+
|																								 |
|	CEmployee implementation																	 |
|																								 |
+-----------------------------------------------------------------------------------------------*/
CEmployee::CEmployee()
{
	m_EmployedAt = nullptr;
	this->SetTitle(TITLE_UNEMPLOYED);
	this->SetSalary(0.0f);
	this->SetCompetency(0);
	this->SetDaysEmployeed(0);
	this->ClearStatistics();
}

/*----------------------------------------------------------------------------------------------*/
bool CEmployee::ClearStatistics()
{
	switch(this->GetTitle())
	{
		case TITLE_CHEF:
			return this->CChef::ClearStatistics();
		case TITLE_WAITER:
			return this->CWaiter::ClearStatistics();
		default:
			break;
	}
	return false;
}

/*----------------------------------------------------------------------------------------------*/
unsigned int CEmployee::GetStatistic(int id, int index)
{
	switch(this->GetTitle())
	{
		case TITLE_CHEF:
			return this->CChef::GetStats(id, index);
		case TITLE_WAITER:
			return this->CWaiter::GetStats(id, index);
		default:
			break;
	}
	return 0;	
}

/*----------------------------------------------------------------------------------------------*/
void CEmployee::LoadFromFile(std::ifstream &infile)
{
	infile.read(reinterpret_cast<char*>(&this->m_Data), sizeof(m_Data));

	this->CManager::LoadFromFile(infile);
	this->CWaiter::LoadFromFile(infile);
	this->CChef::LoadFromFile(infile);
}

/*----------------------------------------------------------------------------------------------*/
void CEmployee::SaveToFile(std::ofstream &outfile)
{
	outfile.write(reinterpret_cast<const char*>(&this->m_Data), sizeof(m_Data));

	this->CManager::SaveToFile(outfile);
	this->CWaiter::SaveToFile(outfile);
	this->CChef::SaveToFile(outfile);
}

/*----------------------------------------------------------------------------------------------*/
bool CEmployee::SetStatistic(int id, unsigned int statistic, int index)
{
	switch(this->GetTitle())
	{
		case TITLE_CHEF:
			return this->CChef::SetStats(id, statistic, index);
		case TITLE_WAITER:
			return this->CWaiter::SetStats(id, statistic, index);
		default:
			break;
	}
	return false;
}

/*----------------------------------------------------------------------------------------------*/
void CEmployee::ShiftStats()
{
	switch(this->GetTitle())
	{
		case TITLE_CHEF:
			this->CChef::ShiftStats();
			break;
		case TITLE_WAITER:
			this->CWaiter::ShiftStats();
			break;
		default:
			break;
	}
}

/*-----------------------------------------------------------------------------------------------+
|																								 |
|	CChef implementation																		 |
|																								 |
+-----------------------------------------------------------------------------------------------*/
bool CChef::ClearStatistics()
{
	for(unsigned short i = 0 ; i < employee_stats_count ; i++)
	{
		stats[i].pizzas_cooked = 0;
	}
	return true;
}

unsigned int CChef::GetStats(int id, int index)
{
	if (id == PIZZAS_COOKED && index >= 0 && index < employee_stats_count)
	{
		return stats[index].pizzas_cooked;
	}
	return 0;
}

bool CChef::SetStats(int id, unsigned int statistic, int index)
{
	if (id == PIZZAS_COOKED && index >= 0 && index < employee_stats_count)
	{
		stats[index].pizzas_cooked = statistic;
		return true;
	}
	return false;
}

void CChef::ShiftStats()
{
	stats[0].pizzas_cooked += stats[INDEX_STATS_CURRENT].pizzas_cooked;

	for(unsigned short i = INDEX_STATS_CURRENT ; i > 1 ; i--)
	{
		stats[i] = stats[i-1];
	}
	stats[1].pizzas_cooked = 0;
}

/*-----------------------------------------------------------------------------------------------+
|																								 |
|	CWaiter implementation																		 |
|																								 |
+-----------------------------------------------------------------------------------------------*/
bool CWaiter::ClearStatistics()
{
	for(unsigned short i = 0 ; i < employee_stats_count ; i++)
	{
		stats[i].pizzas_ordered = 0;
		stats[i].pizzas_served = 0;
	}
	return true;
}

unsigned int CWaiter::GetStats(int id, int index)
{
	if (index >= 0 && index < employee_stats_count)
	{
		switch(id)
		{
			case PIZZAS_ORDERED:
				return stats[index].pizzas_ordered;
			case PIZZAS_SERVED:
				return stats[index].pizzas_served;
		}
	}
	return 0;
}

bool CWaiter::SetStats(int id, unsigned int statistic, int index)
{
	if (index >= 0 && index < employee_stats_count)
	{
		switch(id)
		{
			case PIZZAS_ORDERED:
				stats[index].pizzas_ordered = statistic;
				return true;
			case PIZZAS_SERVED:
				stats[index].pizzas_served = statistic;
				return true;
		}
	}
	return false;
}

void CWaiter::ShiftStats()
{
	stats[0].pizzas_ordered += stats[INDEX_STATS_CURRENT].pizzas_ordered;
	stats[0].pizzas_served += stats[INDEX_STATS_CURRENT].pizzas_served;

	for(unsigned short i = INDEX_STATS_CURRENT ; i > 1 ; i--)
	{
		stats[i] = stats[i-1];
	}
	stats[1].pizzas_ordered = 0;
	stats[1].pizzas_served = 0;
}