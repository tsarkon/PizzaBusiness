#include <cmath>
#include <vector>
#include <queue>
#include "list.h"
#include "sim_main.h"
#include "datarest.h"
#include "datapool.h"
#include <cstdlib>
#include <algorithm>
#include <fstream>
#include <iostream>
#include <random>

const int MAX_STATS = 7;
const int NUM_OF_MINUTES = (24 * 60);

using namespace std;

/*-----------------------------------------------------------------------------------------------+
|																								 |
|	CSimulator implementation																	 |
|																								 |
+-----------------------------------------------------------------------------------------------*/
CSimulator::CSimulator()
{
	moneyFromPizzas = 0.0;
	customerID = 0;
	currentMinute = 1;

}

/*----------------------------------------------------------------------------------------------*/
CSimulator::~CSimulator()
{
}

/*----------------------------------------------------------------------------------------------*/
void CSimulator::SimulateTurn()
{
	unsigned int totalCustomers = 0;

	
	COwner *pOwner = this->GetHumanPlayer();
	for (unsigned int c = 1; c <= pOwner->GetRestaurantCount(); c++)
	{
		CRestaurant *pRestaurant = pOwner->GetRestaurant(c);

		moneyFromPizzas = 0.0;
		currentMinute = 1;	
		customerID = 0;		

		waiterVec.clear();
		cookVec.clear();
		managerVec.clear();
		ovens.clear();
		chairPool.clear();
		customerPool.clear();
		
		while (!pizzasToBePrepared.empty()) pizzasToBePrepared.pop();
		while (!pizzasToBeCooked.empty()) pizzasToBeCooked.pop();
		while (!finishedPizzas.empty()) finishedPizzas.pop();

		FillEmployeeVectors(pRestaurant);
		FillOvenVector(pRestaurant);
		
		totalCustomers = DetNumOfCusts(pRestaurant);
		
		customerPool.resize(totalCustomers);
		GenerateCustomerLikes(customerPool, &this->m_DataPool);

		chairPool.resize(pRestaurant->GetChairCount());

		SetArrivalTimes();

		// Designated initializers initialized perfectly in member order sequence to adhere to C++20 specifications
		DayStats *pStats = new DayStats{
			.turn_id = this->GetTurn(),
			.money_made = static_cast<double>(pRestaurant->GetBudget()),
			.popularity = pRestaurant->GetCurrentPopularity(),
			.customers_enter = totalCustomers,
			.customers_nospace = 0,
			.customers_longwait = 0,
			.pizzas_sold = 0
		};

		pRestaurant->m_StatsList.InsertItem(pStats, 1);

		int stats_count = pRestaurant->m_StatsList.GetCount();
		if (stats_count > MAX_STATS) {
			pRestaurant->m_StatsList.DeleteItem(stats_count);
		}

		static std::random_device rd;
		static std::mt19937 rng(rd());

		// C++20 Ranges-based shuffle engine call
		std::ranges::shuffle(ovens, rng);

		/*--------------------------------------------------------------------------------*/
		// Time Loop
		/*--------------------------------------------------------------------------------*/
		for (currentMinute = 1; currentMinute <= NUM_OF_MINUTES; currentMinute++)
		{
			if (currentMinute % 10 == 0)
			{
				std::ranges::shuffle(waiterVec, rng);
				std::ranges::shuffle(cookVec, rng);
			}

			GenerateCustomerArrivals(pStats);
			UpdateWaiterStatuses(pRestaurant, pStats);
			UpdateCookStatuses(pRestaurant);
			UpdateOvens();
			UpdateCustomerStatuses(pStats);
		}

		if (this->DoEndofTurnBankStuff() == 1) {
			continue;
		}

		pRestaurant->DoEndTurnStuff();
		pStats->money_made = pRestaurant->GetBudget() - pStats->money_made;

		List<CEmployee> Workers;
		Workers.SetDeleteFlag(false);
		pRestaurant->GetEmployees(&Workers);
		for (unsigned int i = 1; i <= Workers.GetCount(); i++)
		{
			if (CEmployee *pWorker = Workers.GetItem(i)) {
				pWorker->ShiftStats();
			}
		}
	}

	this->SetTurn(GetTurn() + 1);
}

/*----------------------------------------------------------------------------------------------*/
void CSimulator::GenerateCustomerArrivals(DayStats *pStats)
{
	// Clean modernization to modern range-based loop tracking
	for (auto i = customerPool.begin(); i != customerPool.end(); ++i)
	{
		 if (i->GetArrivalTime() == currentMinute)
		{
			if (!AssignCustomerToChair(i))
			{
				 pStats->customers_nospace++;
				 pStats->popularity--;
			}    
		}
	}
}

/*----------------------------------------------------------------------------------------------*/
int CSimulator::DetNumOfCusts(CRestaurant *restaurant)
{
	int total = 20; 

	if (restaurant->GetCurrentPopularity() >= 0) {
		total += static_cast<int>(std::floor(restaurant->GetCurrentPopularity()));
	}

	if (restaurant->m_StatsList.GetCount() == 0)
	{
		for (unsigned int i = 1; i <= restaurant->m_AdsList.GetCount(); i++)
		{
			unsigned int j = restaurant->m_AdsList.GetItem(i)->quantity;
			switch (restaurant->m_AdsList.GetItem(i)->pAd->GetFactor())
			{
				case 0: total += (3 * j); break;
				case 1: total += (5 * j); break;
				case 2: total += (7 * j); break;
				case 3: total += (9 * j); break;
				case 4: total += (11 * j); break;
				case 5: total += (13 * j); break;
				case 6: total += (15 * j); break;
				case 7: total += (17 * j); break;
				case 8: total += (19 * j); break;
				case 9: total += (20 * j); break;
				case 10: total += (25 * j); break;
			}
		}
	}
	else 
	{
		for (unsigned int i = 1; i <= restaurant->m_AdsList.GetCount(); i++)
		{
			unsigned int j = restaurant->m_AdsList.GetItem(i)->quantity;
			total += static_cast<int>(j * ((restaurant->m_StatsList.GetItem(1)->customers_enter) * (restaurant->m_AdsList.GetItem(i)->pAd->GetFactor() * 0.1)));
		}
	}

	return total;
}