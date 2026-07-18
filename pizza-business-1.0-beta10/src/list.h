#ifndef _JS_LIST_H
#define _JS_LIST_H

#include <vector>
#include <algorithm>
#include <cstddef>

namespace ListH {

template <typename T> 
class List
{
public:
	List() : del(true) {}
	~List() { DeleteAllNodes(); }

	// Prevent accidental copying to avoid double deallocation issues
	List(const List&) = delete;
	List& operator=(const List&) = delete;
	List(List&&) noexcept = default;
	List& operator=(List&&) noexcept = default;

public:
	unsigned int AddItem(T* pItem) {
		m_Items.push_back(pItem);
		return static_cast<unsigned int>(m_Items.size());
	}

	unsigned int GetCount() const { 
		return static_cast<unsigned int>(m_Items.size()); 
	}

	void DeleteAllItems() { 
		DeleteAllNodes(); 
	}

	void DeleteItem(int index) {
		if (index < 1 || index > static_cast<int>(m_Items.size()))
			return;

		size_t idx = static_cast<size_t>(index - 1);
		if (del && m_Items[idx]) {
			delete m_Items[idx];
		}
		m_Items.erase(m_Items.begin() + idx);
	}

	T* GetItem(int index) const {
		if (index < 1 || index > static_cast<int>(m_Items.size()))
			return nullptr;
		return m_Items[static_cast<size_t>(index - 1)];
	}

	unsigned int InsertItem(T* pItem, int index) {
		if (index < 1 || index > static_cast<int>(m_Items.size())) {
			return AddItem(pItem);
		}
		size_t idx = static_cast<size_t>(index - 1);
		m_Items.insert(m_Items.begin() + idx, pItem);
		return static_cast<unsigned int>(index);
	}

	void SetDeleteFlag(bool flag) { 
		del = flag; 
	}

private:
	void DeleteAllNodes() {
		if (del) {
			for (auto item : m_Items) {
				if (item) {
					delete item;
				}
			}
		}
		m_Items.clear();
	}

	std::vector<T*> m_Items;
	bool del;
};

} // namespace ListH

#endif // _JS_LIST_H