#include <iostream>
#include "fastlist.h"
#include "assert.h"

using namespace std;


TFastList::TFastList(std::mt19937* mt1){
   Count = 0;
   mt = mt1;
   max_value = std::numeric_limits<uint32_t>::max();
   dist = std::uniform_int_distribution<uint32_t>(0, max_value);
   Arr = new int[NUM_BITS+1];
   Items = new int[NUM_BITS+1];
};

void TFastList::Add(int i){
	 cout << "adding item " << i << endl;
     Items[Count] = i;
     Arr[i] = Count;
     Count++;
}

void TFastList::Delete(int i){
	cout << "removing item " << i << endl;
     Count--;
     int pos = Arr[i];
     assert(pos >=0);
     int item;
     Arr[i] = -1;
     if (pos < Count){
       item = Items[Count];
       Items[pos] = item;
       Arr[item] = pos;
     }
}

void TFastList::Clear(){
     //memset(&Arr,0xFF,sizeof(Arr));//comment if you don't need lookup
     Count = 0;
}

int TFastList::RandItem(){
     //return Items[MRandom(Count)];
     assert (Count > 0);
     int it = dist(*mt)%Count;
     cout << "count: " << Count << " item: " << it << endl;
     return Items[it];
}

TFastList::~TFastList() {
	delete[] Arr;
	delete[] Items;
}
