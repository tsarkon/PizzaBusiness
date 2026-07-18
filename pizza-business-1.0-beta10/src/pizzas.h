#ifndef _JS_PIZZAS_H
#define _JS_PIZZAS_H
/*----------------------------------------------------------------------------------------------*/
#include "buysell.h"
#include <cstring>
#include <fstream>
#include <string_view>
/*----------------------------------------------------------------------------------------------*/
class CDataPool;
/*----------------------------------------------------------------------------------------------*/
class CPizza
{
public: // construction/destruction
	CPizza();

	// Explicit deep copy constructor to bypass List's deleted copy semantics
	CPizza(const CPizza& other);

	// Explicit deep copy assignment operator
	CPizza& operator=(const CPizza& other);

	// Explicit move semantics
	CPizza(CPizza&& other) noexcept = default;
	CPizza& operator=(CPizza&& other) noexcept = default;

public: // functions
	// ingredients
	bool AddIngredient(CIngredient *pIngredient);
	CIngredient* GetIngredient(unsigned int index);
	unsigned int GetIngredientCount() { return m_IngList.GetCount(); }
	bool IsIngredientIncluded(CIngredient *pIngredient);
	void RemoveAllIngredients();
	void RemoveIngredient(CIngredient *pIngredient);

	// pricing
	float GetProductionCost();

	// name
	std::string_view GetName() const { return m_Data.name; } // Modern accessor
	void SetName(std::string_view name); // Use string_view

	void LoadFromFile(std::ifstream &infile, CDataPool &dataPool);
	void SaveToFile(std::ofstream &outfile);

private: // data
	List<CIngredient> m_IngList;

	struct {
		char name[256];
		// reserved for file loading/saving
		unsigned int ingCount;
	} m_Data;

	// ingredient item structure
	struct PizzaIng {
		unsigned int iId;
	};
};
/*----------------------------------------------------------------------------------------------*/
class CPizzaObject
{
public:
	CPizzaObject() {
		this->SetPrice(0.0f);
		this->ForSale(true);
	}
	CPizzaObject(CPizza *pPizza);

	// Explicit copy operations to cascade the deep-copy safety downstream
	CPizzaObject(const CPizzaObject& other);
	CPizzaObject& operator=(const CPizzaObject& other);

	// Explicit move semantics
	CPizzaObject(CPizzaObject&& other) noexcept = default;
	CPizzaObject& operator=(CPizzaObject&& other) noexcept = default;

	void LoadFromFile(std::ifstream &infile, CDataPool &dataPool);
	void SaveToFile(std::ofstream &outfile);

public:
	CPizza* GetPizza() { return &m_Pizza; }

	float GetPrice() { return m_Data.fPrice; }
	void SetPrice(float price) { m_Data.fPrice = price; }

	void ForSale(bool bForSale) { m_Data.bForSale = bForSale; }

private:
	CPizza m_Pizza;
	struct {
		float fPrice;
		bool bForSale;
	} m_Data;
};
#endif