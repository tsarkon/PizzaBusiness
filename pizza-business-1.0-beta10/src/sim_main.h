#pragma once
#define DEBUG_SIM

// Ensure wxWidgets macro definitions do not conflict with STL headers
#ifdef new
#undef new
#endif

#include <list>
#include <vector>
#include <queue>
#include <map>
#include <fstream>
#include <algorithm>
#include <cmath>
#include <string>

#include "pbengine.h"
#include "action.h"
#include "list.h"

using namespace ListH;

// Forward declarations for external framework objects
class CIngredient;
class CPizzaObject;
class CRestaurant;
class DayStats;
class CDataPool;
class CEmployee;

// Modern type alias replacing legacy typedef
using CustLikes = std::map<CIngredient*, int>;

/*----------------------------------------------------------------------------------------------*/
// 1. SimCustomer Definition
/*----------------------------------------------------------------------------------------------*/
class SimCustomer
{
private:
	int customerID;
	STATUS currentStatus;
	int statusEnd;
	int arrivalTime; 

public:
	SimCustomer() : customerID(-1), currentStatus(NOT_BUSY), statusEnd(0), arrivalTime(0) {}
	
	int GetCustomerID() const { return customerID; }
	void SetCustomerID(int id) { customerID = id; }
	
	STATUS GetCurrentStatus() const { return currentStatus; }
	void SetCurrentStatus(STATUS s) { currentStatus = s; }
	
	int GetStatusEnd() const { return statusEnd; }
	void SetStatusEnd(int end) { statusEnd = end; }

	int GetArrivalTime() const { return arrivalTime; }
	void SetArrivalTime(int time) { arrivalTime = time; }
};

/*----------------------------------------------------------------------------------------------*/
// 2. SimChair Definition
/*----------------------------------------------------------------------------------------------*/
class SimChair
{
private:
	SimCustomer* occupant;
	bool occupied;

public:
	SimChair() : occupant(nullptr), occupied(false) {}
	
	bool IsChairOccupied() const { return occupied; }
	void SetOccupant(SimCustomer* cust) { occupant = cust; occupied = (cust != nullptr); }
	SimCustomer* GetOccupant() { return occupant; }
};

/*----------------------------------------------------------------------------------------------*/
// 3. SimOrder Definition
/*----------------------------------------------------------------------------------------------*/
class SimOrder
{
public:
	SimOrder() : ordererID(-1) {}
	~SimOrder() = default; // Defaulted inline to resolve undefined symbol linker errors

	// Rule of Five to ensure full copyability and movability
	SimOrder(const SimOrder&) = default;
	SimOrder& operator=(const SimOrder&) = default;
	SimOrder(SimOrder&&) noexcept = default;
	SimOrder& operator=(SimOrder&&) noexcept = default;

	int GetOrdererID() const { return ordererID; }
	void SetOrdererID(int id) { ordererID = id; }
	
	std::vector<SimChair>::iterator GetChairOfOrderer() { return chair; }
	void SetChairOfOrderer(std::vector<SimChair>::iterator tableTemp) { chair = tableTemp; }
	
	CPizzaObject* GetPizza() { return &pizza; }
	void SetPizza(CPizzaObject* newPizza) { if (newPizza) pizza = *newPizza; }

private:
	int ordererID = -1; 
	std::vector<SimChair>::iterator chair;
	CPizzaObject pizza;
};

/*----------------------------------------------------------------------------------------------*/
// 4. SimOvenSlot Definition
/*----------------------------------------------------------------------------------------------*/
class SimOvenSlot
{
private:
	SimOrder order;
	int timeRemaining;

public:
	SimOvenSlot() : timeRemaining(0) {}
	
	int GetTimeRemaining() const { return timeRemaining; }
	void SetTimeRemaining(int time) { timeRemaining = time; }
	SimOrder GetOrder() { return order; }
	void SetOrder(SimOrder newOrder) { order = newOrder; }
};

/*----------------------------------------------------------------------------------------------*/
// 5. SimEmployee Base & Derived Definitions
/*----------------------------------------------------------------------------------------------*/
class SimEmployee
{
public:
	SimEmployee() : actualEmployee(nullptr), id(-1), currentStatus(NOT_BUSY), statusEnd(0) {}
	virtual ~SimEmployee() = default;

	STATUS GetCurrentStatus() const { return currentStatus; }
	void SetCurrentStatus(STATUS s) { currentStatus = s; }
	
	int GetStatusEnd() const { return statusEnd; }
	void SetStatusEnd(int end) { statusEnd = end; }

public:
	CEmployee* actualEmployee;	
	int id;

private:
	STATUS currentStatus;
	int statusEnd;
};

class SimWaiter : public SimEmployee
{
public:
	SimWaiter() = default;
	virtual ~SimWaiter() = default; // Defined inline to resolve destructor linker error

	std::vector<SimChair>::iterator GetCurrentCustomerChair() { return currentCustomerChair; }
	void SetCurrentCustomerChair(std::vector<SimChair>::iterator chair) { currentCustomerChair = chair; }
	
	SimOrder GetCurrentOrder() { return currentOrder; }
	void SetCurrentOrder(SimOrder newOrder) { currentOrder = newOrder; }

private:
	std::vector<SimChair>::iterator currentCustomerChair;
	SimOrder currentOrder;
};

class SimCook : public SimEmployee
{
public:
	SimCook() = default;
	virtual ~SimCook() = default; // Inline virtual destructor fixes vtable & linker errors

	SimOrder GetCurrentOrder() { return currentOrder; }
	void SetCurrentOrder(SimOrder newOrder) { currentOrder = newOrder; }

private:
	SimOrder currentOrder;
};

class SimManager : public SimEmployee
{
public:
	SimManager();
	~SimManager();
	std::vector<SimChair>::iterator GetCurrentCustomerChair();
	void SetCurrentCustomerChair(std::vector<SimChair>::iterator customer);
	SimOrder GetCurrentOrder();
	void SetCurrentOrder(SimOrder newOrder);

private:
	SimOrder currentOrder;
	std::vector<SimChair>::iterator currentCustomerChair;
};

/*----------------------------------------------------------------------------------------------*/
// 6. CSimulator Definition
/*----------------------------------------------------------------------------------------------*/
class CSimulator : public CGameEngine
{
public:
	CSimulator();
	~CSimulator();

public:
	void SimulateTurn();

private:
	int DetNumOfCusts(CRestaurant *restaurant);
	void GenerateCustomerArrivals(DayStats *pStats);
	SimOrder GenerateOrder(std::vector<SimChair>::iterator chair, CRestaurant *pRestaurant);
	int DetCustLikeRatingOfPizza(SimCustomer &cust, CPizzaObject *p);
	bool CustomerWillBuyPizza(int pizzaLikeRating, CPizzaObject *p);
	CPizzaObject* DetermineCustsFavoritePizza(SimCustomer &cust, List<CPizzaObject> *availablePizzas, int &favRating);

	// Inline stubs implemented below to completely satisfy the linker constraints
	void GenerateCustomerLikes(std::vector<SimCustomer> &custs, CDataPool *pData) {}
	void SetArrivalTimes() {}
	void FillEmployeeVectors(CRestaurant* restaurant) {}
	bool AssignCustomerToChair(std::vector<SimCustomer>::iterator i) { return false; }
	void FillOvenVector(CRestaurant* restaurant) {}
	void UpdateWaiterStatuses(CRestaurant *pRestaurant, DayStats *pStats) {}
	void UpdateCookStatuses(CRestaurant *pRestaurant) {}
	void UpdateCustomerStatuses(DayStats *pStats) {}
	void UpdateOvens() {}

private:
	double moneyFromPizzas;
	int customerID;
	int currentMinute;
	std::vector<SimChair> chairPool;        
	std::vector<SimCustomer> customerPool;  
	std::vector<SimWaiter> waiterVec;   
	std::vector<SimCook> cookVec;       
	std::vector<SimManager> managerVec; 
	std::vector<SimOvenSlot> ovens;        

	std::queue<SimOrder> pizzasToBePrepared;
	std::queue<SimOrder> pizzasToBeCooked;
	std::queue<SimOrder> finishedPizzas;
};