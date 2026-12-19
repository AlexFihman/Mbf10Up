#ifndef fastlist
#define fastlist
#include <random>
#include "mbf16c.h"

using namespace std;

class TFastList{
private:
	mt19937* mt;
	uint32_t max_value;
	std::uniform_int_distribution<uint32_t> dist;
public:
	TFastList(mt19937* mt1);
	~TFastList();
	int  Count;
	int*  Arr;
	int*  Items;

	void  Add(int i);
	void  Delete(int i);
	void  Clear();
	int   RandItem();
};
#endif
