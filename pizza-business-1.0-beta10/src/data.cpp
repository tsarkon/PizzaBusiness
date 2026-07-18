#ifdef _ENT_EDITOR
#include <windows.h>
#endif

#include <iostream>
#include <fstream>	
#include <string>
#include <cstring>
#include <cstdio>
#include "data.h"
#include <limits>
#include <type_traits>

using namespace std;
/*----------------------------------------------------------------------------------------------*/
typedef struct tagPBD_SUBHEADER {
	unsigned int count;
}PBD_SUBHEADER;

typedef struct tagPBD_CAT_HEADER {
	char name[256];
	unsigned int count;
}PBD_CAT_HEADER;
/*----------------------------------------------------------------------------------------------*/
bool Entities_LoadFile(const char* filename, PBD_DATA &data)
{
	ifstream infile(filename, ios::in | ios::binary);
	std::cout << "INFO: Loading '" << filename << "' ..." << std::endl;

	if (!infile.is_open()) {
		std::cout << "ERROR: Could not open file '" << filename << "'." << std::endl;
		return false;
	}

	// Get file size for safety checks later
	infile.seekg(0, ios::end);
	long fileSize = (long)infile.tellg();
	infile.seekg(0, ios::beg);

	// 1. Read the main File Header
	if (!infile.read((char*)&data.Header, sizeof(FileHeader))) {
		return false;
	}
	
	// Safety: Ensure flags are set if they were passed as 0
	if (data.dwFlags == 0) data.dwFlags = 0xFFFFFFFF;

	// --- HELPER LAMBDA: Corrected to take 'long offset' ---
	auto SafeReadList = [&](long targetOffset, size_t elementSize, auto& targetList, const char* label) {
		if (targetOffset <= 0) return false;
		
		// Jump to the offset specified in the header
		infile.seekg(targetOffset, ios::beg);

		PBD_SUBHEADER subHeader;
		if (!infile.read((char*)&subHeader, sizeof(PBD_SUBHEADER))) return false;

		// CRITICAL: Check if count is sane (e.g., less than 10k and fits in file)
		long currentPos = (long)infile.tellg();
		if (subHeader.count > 10000 || (currentPos + (subHeader.count * (long)elementSize) > fileSize)) {
			std::cout << "WARNING: Corrupt count (" << subHeader.count << ") for " << label << ". Skipping." << std::endl;
			return false;
		}

		for (unsigned int i = 0; i < subHeader.count; ++i) {
			// This 'using' line helps the compiler determine what type of object to 'new'
			using ItemType = std::remove_pointer_t<decltype(targetList.GetItem(1))>;
			ItemType* pItem = new ItemType;
			
			if (infile.read((char*)pItem, elementSize)) {
				targetList.AddItem(pItem);
			} else {
				delete pItem;
				break;
			}
		}
		return true;
	};

	// 2. Read Ages and Competency (Simple structs, not lists)
	if (data.dwFlags & DATA_AGE) {
		infile.seekg(data.Header.offset_ages, ios::beg);
		infile.read((char*)&data.Age, sizeof(MinMax));
	}
	if (data.dwFlags & DATA_COMPETENCY) {
		infile.seekg(data.Header.offset_compentency, ios::beg);
		infile.read((char*)&data.Competency, sizeof(MinMax));
	}

	// 3. Read the Lists using the Header Offsets
	if (data.dwFlags & DATA_FIRSTNAMES) {
		SafeReadList(data.Header.offset_firstnames, sizeof(CharName), data.FirstnameList, "Firstnames");
	}
	if (data.dwFlags & DATA_LASTNAMES) {
		SafeReadList(data.Header.offset_lastnames, sizeof(CharName), data.LastnameList, "Lastnames");
	}
	if (data.dwFlags & DATA_DESC) {
		SafeReadList(data.Header.offset_desc, sizeof(CharDesc), data.DescList, "Descriptions");
	}
	if (data.dwFlags & DATA_OVENS) {
		SafeReadList(data.Header.offset_ovens, sizeof(OvenData), data.TableList, "Ovens");
	}
	if (data.dwFlags & DATA_TABLES) {
		SafeReadList(data.Header.offset_tables, sizeof(TableData), data.TableList, "Tables");
	}

	// ... Continue for Ads and Ingredients using the nested logic provided previously ...

// 4. Read Advertisements (Nested: Category -> List of Ads)
		if (data.dwFlags & DATA_ADS) {
			if (data.Header.offset_ads > 0) {
				infile.seekg(data.Header.offset_ads, ios::beg);
	
				PBD_SUBHEADER subHeader;
				if (infile.read((char*)&subHeader, sizeof(PBD_SUBHEADER))) {
					
					// Sanity check: Ensure category count isn't impossible
					if (subHeader.count < 1000 && (long)infile.tellg() + (subHeader.count * sizeof(PBD_CAT_HEADER)) <= fileSize) {
						for (unsigned int i = 0; i < subHeader.count; i++) {
							PBD_CAT_HEADER catHeader;
							if (!infile.read((char*)&catHeader, sizeof(PBD_CAT_HEADER))) break;
	
							AdCategory* pNewCat = new AdCategory;
							// Use strncpy to ensure we don't overflow the buffer if file is corrupt
							strncpy(pNewCat->name, catHeader.name, 255);
							pNewCat->name[255] = '\0';
	
							// Read items within this category
							for (unsigned int j = 0; j < catHeader.count; j++) {
								// Safety: Check if remaining file can hold this many AdData items
								if ((long)infile.tellg() + (long)sizeof(AdData) > fileSize) break;
	
								AdData* pAd = new AdData;
								if (infile.read((char*)pAd, sizeof(AdData))) {
									pNewCat->Ads.AddItem(pAd);
								} else {
									delete pAd;
									break;
								}
							}
							data.AdCatList.AddItem(pNewCat);
						}
					}
				}
			}
		}
	
		// 5. Read Ingredients (Nested: Category -> List of Ingredients)
		if (data.dwFlags & DATA_INGREDIENTS) {
			if (data.Header.offset_ingredients > 0) {
				infile.seekg(data.Header.offset_ingredients, ios::beg);
	
				PBD_SUBHEADER subHeader;
				if (infile.read((char*)&subHeader, sizeof(PBD_SUBHEADER))) {
					
					if (subHeader.count < 1000 && (long)infile.tellg() + (subHeader.count * sizeof(PBD_CAT_HEADER)) <= fileSize) {
						for (unsigned int i = 0; i < subHeader.count; i++) {
							PBD_CAT_HEADER catHeader;
							if (!infile.read((char*)&catHeader, sizeof(PBD_CAT_HEADER))) break;
	
							IngCategory* pNewCat = new IngCategory;
							strncpy(pNewCat->name, catHeader.name, 255);
							pNewCat->name[255] = '\0';
	
							for (unsigned int j = 0; j < catHeader.count; j++) {
								if ((long)infile.tellg() + (long)sizeof(IngData) > fileSize) break;
	
								IngData* pIng = new IngData;
								if (infile.read((char*)pIng, sizeof(IngData))) {
									pNewCat->Ingredients.AddItem(pIng);
								} else {
									delete pIng;
									break;
								}
							}
							data.IngCatList.AddItem(pNewCat);
						}
					}
				}
			}
		}
	
		// 6. Read Recipes (Simple List)
		if (data.dwFlags & DATA_RECIPES) {
			SafeReadList(data.Header.offset_recipes, sizeof(RecipeData), data.RecipeList, "Recipes");
		}
	
		infile.close();
		std::cout << "INFO: Successfully loaded '" << filename << "'." << std::endl;
		return true;
	}
/*----------------------------------------------------------------------------------------------*/
#ifdef _ENT_EDITOR
#ifdef _WINDOWS
void Entities_SaveFile(char* filename, PBD_DATA &data)
{
	unsigned int c = 0 ; // counter

	// create the file
	HANDLE hFile = CreateFile(filename, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, 
		FILE_ATTRIBUTE_NORMAL, NULL);

	if(hFile == INVALID_HANDLE_VALUE)
	{
		char error[2048];
		sprintf(error, "Could not open file: \"%s\"", filename); 
		MessageBox(0, error, "Error", MB_OK);
		return;
	}

	LONG offset = 0;
	DWORD written;

	// write the header
	WriteFile(hFile, &data.Header, sizeof(FileHeader), &written, NULL);
	data.Header.offset_ages = (offset += written);

	// write the age
	WriteFile(hFile, &data.Age, sizeof(MinMax), &written, NULL);
	data.Header.offset_compentency = (offset += written);

	// write the compentency
	WriteFile(hFile, &data.Competency, sizeof(MinMax), &written, NULL);
	data.Header.offset_firstnames = (offset += written);

	// write the header for the firstname list
	PBD_SUBHEADER fname_header;
	fname_header.count = data.FirstnameList.GetCount();
	WriteFile(hFile, &fname_header, sizeof(PBD_SUBHEADER), &written, NULL);
	data.Header.offset_lastnames = (offset += written);
	// write the firstname objects in list
	for(c = 1 ; c <= data.FirstnameList.GetCount() ; c++)
	{
		CharName *pItem = data.FirstnameList.GetItem(c);
		WriteFile(hFile, pItem, sizeof(CharName), &written, NULL);
		data.Header.offset_lastnames = (offset += written);
	}

	// write the header for the lastname list
	PBD_SUBHEADER lname_header;
	lname_header.count = data.LastnameList.GetCount();
	WriteFile(hFile, &lname_header, sizeof(PBD_SUBHEADER), &written, NULL);
	data.Header.offset_desc = (offset += written);
	// write the firstname objects in list
	for(c = 1 ; c <= data.LastnameList.GetCount() ; c++)
	{
		CharName *pItem = data.LastnameList.GetItem(c);
		WriteFile(hFile, pItem, sizeof(CharName), &written, NULL);
		data.Header.offset_desc = (offset += written);
	}

	// write the header for the description list
	PBD_SUBHEADER desc_header;
	desc_header.count = data.DescList.GetCount();
	WriteFile(hFile, &desc_header, sizeof(PBD_SUBHEADER), &written, NULL);
	data.Header.offset_chair_price = (offset += written);
	// write the firstname objects in list
	for(c = 1 ; c <= data.DescList.GetCount() ; c++)
	{
		CharDesc *pItem = data.DescList.GetItem(c);
		WriteFile(hFile, pItem, sizeof(CharDesc), &written, NULL);
		data.Header.offset_chair_price = (offset += written);
	}

	// write the chair price
	WriteFile(hFile, &data.Chair, sizeof(ChairPrice), &written, NULL);
	data.Header.offset_ovens = (offset += written);

	// write the header for the oven list
	PBD_SUBHEADER oven_header;
	oven_header.count = data.OvenList.GetCount();
	WriteFile(hFile, &oven_header, sizeof(PBD_SUBHEADER), &written, NULL);
	data.Header.offset_tables = (offset += written);
	// write the oven objects in list
	for(c = 1 ; c <= data.OvenList.GetCount() ; c++)
	{
		OvenData *pItem = data.OvenList.GetItem(c);
		WriteFile(hFile, pItem, sizeof(OvenData), &written, NULL);
		data.Header.offset_tables = (offset += written);
	}

	// write the header for the table list
	PBD_SUBHEADER table_header;
	table_header.count = data.TableList.GetCount();
	WriteFile(hFile, &table_header, sizeof(PBD_SUBHEADER), &written, NULL);
	data.Header.offset_ads = (offset += written);
	// write the table objects in list
	for(c = 1 ; c <= data.TableList.GetCount() ; c++)
	{
		TableData *pItem = data.TableList.GetItem(c);
		WriteFile(hFile, pItem, sizeof(TableData), &written, NULL);
		data.Header.offset_ads = (offset += written);
	}

	// write the header for the AdCategory list
	PBD_SUBHEADER ad_cat_header;
	ad_cat_header.count = data.AdCatList.GetCount();
	WriteFile(hFile, &ad_cat_header, sizeof(PBD_SUBHEADER), &written, NULL);
	data.Header.offset_ingredients = (offset += written);
	// write each category
	for(c = 1 ; c <= data.AdCatList.GetCount() ; c++)
	{
		AdCategory *pCat = data.AdCatList.GetItem(c);
		// write the category header
		PBD_CAT_HEADER cat_header;
		strcpy(cat_header.name, pCat->name);
		cat_header.count = pCat->Ads.GetCount();
		WriteFile(hFile, &cat_header, sizeof(PBD_CAT_HEADER), &written, NULL);
		data.Header.offset_ingredients = (offset += written);
		// write each advertisement object
		for(unsigned int i = 1 ; i <= pCat->Ads.GetCount() ; i++)
		{
			AdData *pData = pCat->Ads.GetItem(i);
			WriteFile(hFile, pData, sizeof(AdData), &written, NULL);
			data.Header.offset_ingredients = (offset += written);
		}
	}

	// write the header for the IngCategory list
	PBD_SUBHEADER ing_cat_header;
	ing_cat_header.count = data.IngCatList.GetCount();
	WriteFile(hFile, &ing_cat_header, sizeof(PBD_SUBHEADER), &written, NULL);
	data.Header.offset_recipes = (offset += written);
	// write each category
	short ingredient_id = 0;
	for(c = 1 ; c <= data.IngCatList.GetCount() ; c++)
	{
		IngCategory *pCat = data.IngCatList.GetItem(c);
		// write the category header
		PBD_CAT_HEADER cat_header;
		strcpy(cat_header.name, pCat->name);
		cat_header.count = pCat->Ingredients.GetCount();
		WriteFile(hFile, &cat_header, sizeof(PBD_CAT_HEADER), &written, NULL);
		data.Header.offset_recipes = (offset += written);
		// write each ingredient object
		for(unsigned int i = 1 ; i <= pCat->Ingredients.GetCount() ; i++)
		{
			IngData *pData = pCat->Ingredients.GetItem(i);
			pData->ingredient_id = ingredient_id;
			ingredient_id++;
			WriteFile(hFile, pData, sizeof(IngData), &written, NULL);
			data.Header.offset_recipes = (offset += written);
		}
	}

	// write the header for the RecipeData
	PBD_SUBHEADER recipe_cat_header;
	recipe_cat_header.count = data.RecipeList.GetCount();
	WriteFile(hFile, &recipe_cat_header, sizeof(PBD_SUBHEADER), &written, NULL);
	// write each category
	for(c = 1 ; c <= data.RecipeList.GetCount() ; c++)
	{
		RecipeData *pCat = data.RecipeList.GetItem(c);
		// write the category header
		PBD_CAT_HEADER cat_header;
		strcpy(cat_header.name, pCat->name);
		cat_header.count = pCat->Ingredients.GetCount();
		WriteFile(hFile, &cat_header, sizeof(PBD_CAT_HEADER), &written, NULL);
		// write each recipe ingredient ids
		for(unsigned int i = 1 ; i <= pCat->Ingredients.GetCount() ; i++)
		{
			short *id = pCat->Ingredients.GetItem(i);
			WriteFile(hFile, (char*)id, sizeof(short), &written, NULL);
		}
	}

	// move the cursor to the beginning of the file
	// and write the header again
	SetFilePointer(hFile, 0, 0, FILE_BEGIN);
	WriteFile(hFile, &data.Header, sizeof(FileHeader), &written, NULL);
	
	// close the file
	CloseHandle(hFile);
}
#endif
#endif
/*----------------------------------------------------------------------------------------------*/
bool AdIdAvailable(List<AdCategory> *pCatList, short id)
{
	for(unsigned int c = 1 ; c <= pCatList->GetCount() ; c++)
	{
		AdCategory *pCat = pCatList->GetItem(c);
		for(unsigned int i = 1 ; i <= pCat->Ads.GetCount() ; i++)
		{
			AdData *pData = pCat->Ads.GetItem(i);
			
			if(pData->ad_id == id)
				return false;
		}
	}

	return true;
}
/*----------------------------------------------------------------------------------------------*/
short GetNextAvailableAdID(List<AdCategory> *pCatList)
{
	if(pCatList == 0) return 0;

	for(unsigned short c = 0 ; c < 256 ; c++)
	{
		if(AdIdAvailable(pCatList, c) == true)
			return c;
	}

	return 0;
}
/*----------------------------------------------------------------------------------------------*/
IngData* GetIngredientByID(List<IngCategory> *pCatList, short id)
{
	if(pCatList == 0) return 0;

	for(unsigned int c = 1 ; c <= pCatList->GetCount() ; c++)
	{
		IngCategory *pCat = pCatList->GetItem(c);
		for(unsigned int i = 1 ; i <= pCat->Ingredients.GetCount() ; i++)
		{
			IngData *pData = pCat->Ingredients.GetItem(i);
			
			if(pData->ingredient_id == id)
				return pData;
		}
	}

	return 0;
}
/*----------------------------------------------------------------------------------------------*/
bool IngIdAvailable(List<IngCategory> *pCatList, short id)
{
	for(unsigned int c = 1 ; c <= pCatList->GetCount() ; c++)
	{
		IngCategory *pCat = pCatList->GetItem(c);
		for(unsigned int i = 1 ; i <= pCat->Ingredients.GetCount() ; i++)
		{
			IngData *pData = pCat->Ingredients.GetItem(i);
			
			if(pData->ingredient_id == id)
				return false;
		}
	}

	return true;
}
/*----------------------------------------------------------------------------------------------*/
short GetNextAvailableIngID(List<IngCategory> *pCatList)
{
	if(pCatList == 0) return 0;

	for(unsigned short c = 0 ; c < 256 ; c++)
	{
		if(IngIdAvailable(pCatList, c) == true)
			return c;
	}

	return 0;
}
/*----------------------------------------------------------------------------------------------*/
short GetNextAvailableTableID(List<TableData> *pTableList)
{
	if(pTableList == 0) return 0;

	for(unsigned short c = 0 ; c < 256 ; c++)
	{
		if(TableIdAvailable(pTableList, c) == true)
			return c;
	}

	return 0;
}
/*----------------------------------------------------------------------------------------------*/
bool TableIdAvailable(List<TableData> *pTableList, short id)
{
	for(unsigned int c = 1 ; c <= pTableList->GetCount() ; c++)
	{
		TableData *pData = pTableList->GetItem(c);
			
		if(pData->table_id == id)
			return false;
	}

	return true;
}
/*----------------------------------------------------------------------------------------------*/
short GetNextAvailableOvenID(List<OvenData> *pOvenList)
{
	if(pOvenList == 0) return 0;

	for(unsigned short c = 0 ; c < 256 ; c++)
	{
		if(OvenIdAvailable(pOvenList, c) == true)
			return c;
	}

	return 0;
}
/*----------------------------------------------------------------------------------------------*/
bool OvenIdAvailable(List<OvenData> *pOvenList, short id)
{
	for(unsigned int c = 1 ; c <= pOvenList->GetCount() ; c++)
	{
		OvenData *pData = pOvenList->GetItem(c);
			
		if(pData->oven_id == id)
			return false;
	}

	return true;
}
/*----------------------------------------------------------------------------------------------*/




