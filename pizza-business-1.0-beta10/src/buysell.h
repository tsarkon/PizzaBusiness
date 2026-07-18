#ifndef _JS_BUYSELL_H
#define _JS_BUYSELL_H

#include <string>
#include <string_view>
#include <fstream>
#include <algorithm>
#include "list.h"

using namespace ListH;

/*----------------------------------------------------------------------------------------------*/
class CAdvertisement;
class CIngredient;
/*----------------------------------------------------------------------------------------------*/
class CAdCategory
{
public:
    std::string_view GetName() const { return m_Name; }
    void SetName(std::string_view name) { m_Name = name; }

public:
    List<CAdvertisement> AdList;

private:
    std::string m_Name;
};
/*----------------------------------------------------------------------------------------------*/
class CAdvertisement
{
public:
    CAdvertisement() : m_fPrice(0.0f), m_iFactor(0), m_iId(0) {}
    ~CAdvertisement() = default;

public:
    std::string_view GetDescription() const { return m_strDescription; }
    void SetDescription(std::string_view desc) { m_strDescription = desc; }

    short GetFactor() const { return m_iFactor; }
    void SetFactor(short factor) { m_iFactor = factor; }

    short GetId() const { return m_iId; }
    void SetId(short id) { m_iId = id; }

    float GetPrice() const { return m_fPrice; }
    void SetPrice(float price) { m_fPrice = price; }

private:
    std::string m_strDescription;
    float m_fPrice;
    short m_iFactor;
    short m_iId;
};
/*----------------------------------------------------------------------------------------------*/
class CIngCategory
{
public:
    std::string_view GetName() const { return m_Name; }
    void SetName(std::string_view name) { m_Name = name; }

public:
    List<CIngredient> IngList;

private:
    std::string m_Name;
};
/*----------------------------------------------------------------------------------------------*/
class CIngredient
{
public:
    CIngredient(CIngCategory *pIngCategory)
        : m_pCategory(pIngCategory), m_fPrice(0.0f), m_iQuality(0), 
          m_iWeight(0), m_iVenderID(0), m_iId(0) {}
    ~CIngredient() = default;

public:
    CIngCategory* GetCategory() const { return m_pCategory; }

    std::string_view GetName() const { return m_strName; }
    void SetName(std::string_view name) { m_strName = name; }

    std::string_view GetDescription() const { return m_strDescription; }
    void SetDescription(std::string_view desc) { m_strDescription = desc; }

    short GetId() const { return m_iId; }
    void SetId(short id) { m_iId = id; }

    float GetPrice() const { return m_fPrice; }
    void SetPrice(float price) { m_fPrice = price; }

    short GetQuality() const { return m_iQuality; }
    void SetQuality(short quality) { m_iQuality = quality; }

    short GetWeight() const { return m_iWeight; }
    void SetWeight(short weight) { m_iWeight = weight; }

    short GetVenderID() const { return m_iVenderID; }
    void SetVenderID(short id) { m_iVenderID = id; }

private:
    std::string m_strName;
    std::string m_strDescription;
    float m_fPrice;
    short m_iQuality;
    short m_iWeight;
    short m_iVenderID;
    short m_iId;

    CIngCategory *m_pCategory;
};
/*----------------------------------------------------------------------------------------------*/
struct AdItem {
	CAdvertisement *pAd;
	unsigned int quantity;
};

struct AdFileData {
	short iId;
	unsigned int quantity;
};
/*----------------------------------------------------------------------------------------------*/
// NOTE: the following structures are used for organizational purposes of the
// ingredients in the CRestaurant class
struct IngItem {
	short life_left;
};

struct Ingredient {
	CIngredient *pIngredient;
	List<IngItem> IngList;
};

struct IngCat {
	CIngCategory *pCategory;
	List<Ingredient> ingredients;
};

struct IngFileData {
	short id;
	short life_left;
};
/*----------------------------------------------------------------------------------------------*/
#endif





