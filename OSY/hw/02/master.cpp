#ifndef __PROGTEST__
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <cassert>
#include <cmath>
using namespace std;
#endif /* __PROGTEST__ */

const int TABLE_SIZE = 32;

struct CBlockHeader {
    CBlockHeader *next = nullptr;
    bool isFree;
    int size;
};

class CMemHandler {
    int heapDone = 0;
    uint8_t *startPtr, *endPtr;
    CBlockHeader *tableOfFreeBlocks[TABLE_SIZE] = {nullptr};

    void resetTableOfFreeBlocks(void *memPool, int memSize) {
      for (int i = 31; i >= 5; --i)
        tableOfFreeBlocks[i] = nullptr;
      heapDone = 0;
      startPtr = (uint8_t*) memPool;
      endPtr = startPtr + memSize;
    }

    CBlockHeader *rmFromTableOfFreeBlocks(int i, CBlockHeader *buddy) {
      CBlockHeader *blockToRm = tableOfFreeBlocks[i];

      if (tableOfFreeBlocks[i] == buddy) {
        tableOfFreeBlocks[i] = buddy->next;
        buddy->next = nullptr;
        return buddy;
      }
      while (blockToRm) {
        if (blockToRm->next == buddy) {
          blockToRm->next = buddy->next;
          buddy->next = nullptr;
          break;
        }
        blockToRm = blockToRm->next;
      }
      return buddy;
    }

    void addToTableOfFreeBlocks(int i, CBlockHeader *blockToAdd) {
      if (tableOfFreeBlocks[i] == nullptr) {
        tableOfFreeBlocks[i] = blockToAdd;
      }
      else {
        CBlockHeader *tmp = tableOfFreeBlocks[i];
        tableOfFreeBlocks[i] = blockToAdd;
        blockToAdd->next = tmp;
      }
    }

    bool checkValidHeader(CBlockHeader *header) {
      if (header == nullptr || header->size <= 0 || header->isFree == true) { return false; }
      uint64_t diff = (uint8_t *) header - startPtr;
      return diff % header->size == 0 ? true : false;
    }

    CBlockHeader *findBuddy(CBlockHeader *block) {
      uint64_t offset = (uint64_t) block - (uint64_t) startPtr, buddyOffset = offset ^ block->size;
      CBlockHeader* buddyBlock = (CBlockHeader*)(startPtr + buddyOffset);
      uint8_t *buddyPtr = (uint8_t *) buddyBlock;
      return (buddyPtr >= startPtr && buddyPtr - sizeof(CBlockHeader) - 1 <= endPtr) ? buddyBlock : nullptr;
    }

    CBlockHeader *mergeBlocks(CBlockHeader *block, CBlockHeader *blockBuddy) {
      CBlockHeader *ptr;
      if (block < blockBuddy) { ptr = block; blockBuddy->isFree = true; }
      else { ptr = blockBuddy; block->isFree = true; }
      ptr->size *= 2;
      ptr->isFree = false;
      return ptr;
    }

    CBlockHeader *divideBlock(CBlockHeader *block, int pow) {
      int i = (int) log2(block->size), halfSize = (block->size/2);
      CBlockHeader *secondBlock = (CBlockHeader *) (((uint8_t*) block) + halfSize);

      block->size = secondBlock->size = halfSize;
      block->next = secondBlock->next = nullptr;
      addToTableOfFreeBlocks(i-1, block);
      secondBlock->isFree = true;
      if (i-1 == pow) {return secondBlock;}
      return divideBlock(secondBlock, pow);
    }

    bool freeMemSpaceRec(CBlockHeader * block) {
      if (!checkValidHeader(block)) {return false;}
      CBlockHeader *blockBuddy = findBuddy(block);

      if (blockBuddy == nullptr || blockBuddy->size != block->size || !blockBuddy->isFree) {
        block->isFree = true;
        int pow = (int) log2(block->size);
        addToTableOfFreeBlocks(pow, block);
        --heapDone;
        return true;
      }
      rmFromTableOfFreeBlocks((int) log2(blockBuddy->size), blockBuddy);
      return freeMemSpaceRec(mergeBlocks(block, blockBuddy));
    }
public:
    CMemHandler() = default;

    void createMemSpace(void *memPool, int memSize) {
      resetTableOfFreeBlocks(memPool, memSize);
      uint8_t *blockPtr = startPtr;

      for (int i = 31; i >= 5; --i) {
        int power_of_two = memSize >> i;
        if (power_of_two & 1) {
          CBlockHeader *headerPtr = (CBlockHeader *) blockPtr;
          headerPtr->isFree = true;
          headerPtr->size = (int) pow(2, i);
          headerPtr->next = nullptr;
          tableOfFreeBlocks[i] = headerPtr;
          blockPtr += headerPtr->size;
        }
      }
    }

    void *allocMemSpace(int size) {
      if (size <= 0) {return (void*) nullptr;}
      size += sizeof(CBlockHeader);
      int pow = ceil(log2(size));
      CBlockHeader *blockToAlloc = nullptr;

      for (int i=pow; i <= 31; ++i) {
        if (tableOfFreeBlocks[i]) {
          if (i == pow) { blockToAlloc = rmFromTableOfFreeBlocks(i, tableOfFreeBlocks[i]); }
          else { blockToAlloc = divideBlock(rmFromTableOfFreeBlocks(i, tableOfFreeBlocks[i]), pow); }
          blockToAlloc->isFree = false;
          break;
        }
      }
      if (blockToAlloc) { ++blockToAlloc; ++heapDone; }
      return (void *) blockToAlloc;
    }

    bool freeMemSpace(void * blk) {
      if (blk == nullptr) { return false; }
      CBlockHeader *block = (CBlockHeader *) blk - 1;
      return freeMemSpaceRec(block);
    }

    int getHeapDone() {
      return heapDone;
    }
};

CMemHandler g_memHandler;

void   HeapInit    ( void * memPool, int memSize ) {
  g_memHandler.createMemSpace(memPool, memSize);
}
void * HeapAlloc   ( int    size ) {
  return g_memHandler.allocMemSpace(size);
}
bool   HeapFree    ( void * blk ) {
  return g_memHandler.freeMemSpace(blk);
}
void   HeapDone    ( int  * pendingBlk ) {
  *pendingBlk = g_memHandler.getHeapDone();
}

// todo delete this tester
// ================================== TESTER ================================== //
#include <iostream>
#include <vector>

struct usedMemory {
    usedMemory(uint8_t *p, int s, int v) : pointer(p), size(s), value(v) {}
    uint8_t *pointer;
    int size, value;
};

vector<usedMemory> usedBlocks;

void randomWithCheck() {
  // srand(2);
  uint8_t *p0;
  int pendingBlk;
  static uint8_t	memPool[3 * 104857600];

  memset(memPool, 0, 3 * 104857600);
  HeapInit(memPool, 209715200);

  //vkládání dat, co to jde
  int added = 0;
  for(int i = 0; i != 50000; ++i) {
    // if(i % 1000 == 0) { cout << i << endl; }
    int size = rand() % (2097152 / 100);
    p0 = (uint8_t*)HeapAlloc(size);

    if(p0) {
      ++added;
      // kontrola, že byl blok prázdný
      // for(uint8_t * i = p0; i != p0 + size; ++i) { assert(*i == 0); }
      memset(p0, added, size);
      usedBlocks.push_back(usedMemory(p0, size, 0));
    }
  }

  // po jednom vkládání a odstraňování dat
  // cout << "po jednom vkládání a odstraňování dat" << endl;
  for(int i = 0; i != 50000; ++i) {
    // if(i % 100 == 0) { cout << i << endl; }

    //náhodné odebrání jednoho prvku
    int toRemove = rand() % usedBlocks.size();
    memset(usedBlocks[toRemove].pointer, 0, usedBlocks[toRemove].size);
    assert(HeapFree(usedBlocks[toRemove].pointer));
    usedBlocks.erase(usedBlocks.begin() + toRemove);

    //náhodné přidání jednoho bloku
    p0 = nullptr;
    int size;
    while(p0 == nullptr) {
      size = rand() % (2097152 / 100);
      p0 = (uint8_t*)HeapAlloc(size);
      ++added;
    }
    // for(uint8_t * i = p0; i != p0 + size; ++i) { assert(*i == 0); }
    memset(p0, added, size);
    usedBlocks.push_back(usedMemory(p0, size, 0));
  }

  //odstranění všech dat
  while(usedBlocks.size() > 0) {
    assert(HeapFree(usedBlocks[0].pointer));
    usedBlocks.erase(usedBlocks.begin());
  }
  HeapDone(&pendingBlk);
  assert(pendingBlk == 0);

  cout << "\033[1;42m Test náhodnými daty s testováním dokončen \033[0m" << endl << endl;
}
// ================================== TESTER ================================== //

#ifndef __PROGTEST__
int main() {
  uint8_t *p0, *p1, *p2, *p3, *p4;
  int pendingBlk;
  static uint8_t memPool[3 * 1048576];

  randomWithCheck();

  HeapInit ( memPool, 1060 );
  assert ((p0 = (uint8_t*) HeapAlloc(40)) != NULL);
  assert ((p1 = (uint8_t*) HeapAlloc(40)) != NULL);
  assert ((p2 = (uint8_t*) HeapAlloc(40)) != NULL);
  assert ((p4 = (uint8_t*) HeapAlloc(40)) != NULL);
  assert (HeapAlloc(3000000000) == nullptr);
  assert (HeapFree(p0));
  HeapDone(&pendingBlk);
  assert (pendingBlk == 3);
  assert (!HeapFree(nullptr));
  assert (!HeapFree(memPool+4096));
  assert (!HeapFree(p2 + 50));

  HeapInit ( memPool, 2097152 );
  assert ( ( p0 = (uint8_t*) HeapAlloc ( 512000 ) ) != NULL );
  memset ( p0, 0, 512000 );
  assert ( ( p1 = (uint8_t*) HeapAlloc ( 511000 ) ) != NULL );
  memset ( p1, 0, 511000 );
  assert ( ( p2 = (uint8_t*) HeapAlloc ( 26000 ) ) != NULL );
  memset ( p2, 0, 26000 );
  HeapDone ( &pendingBlk );
  assert ( pendingBlk == 3 );

  HeapInit ( memPool, 2097152 );
  assert ( ( p0 = (uint8_t*) HeapAlloc ( 1000000 ) ) != NULL );
  memset ( p0, 0, 1000000 );
  assert ( ( p1 = (uint8_t*) HeapAlloc ( 250000 ) ) != NULL );
  memset ( p1, 0, 250000 );
  assert ( ( p2 = (uint8_t*) HeapAlloc ( 250000 ) ) != NULL );
  memset ( p2, 0, 250000 );
  assert ( ( p3 = (uint8_t*) HeapAlloc ( 250000 ) ) != NULL );
  memset ( p3, 0, 250000 );
  assert ( ( p4 = (uint8_t*) HeapAlloc ( 50000 ) ) != NULL );
  memset ( p4, 0, 50000 );
  assert ( HeapFree ( p2 ) );
  assert ( HeapFree ( p4 ) );
  assert ( HeapFree ( p3 ) );
  assert ( HeapFree ( p1 ) );
  assert ( ( p1 = (uint8_t*) HeapAlloc ( 500000 ) ) != NULL );
  memset ( p1, 0, 500000 );
  assert ( HeapFree ( p0 ) );
  assert ( HeapFree ( p1 ) );
  HeapDone ( &pendingBlk );
  assert ( pendingBlk == 0 );

  HeapInit ( memPool, 2359296 );
  assert ( ( p0 = (uint8_t*) HeapAlloc ( 1000000 ) ) != NULL );
  memset ( p0, 0, 1000000 );
  assert ( ( p1 = (uint8_t*) HeapAlloc ( 500000 ) ) != NULL );
  memset ( p1, 0, 500000 );
  assert ( ( p2 = (uint8_t*) HeapAlloc ( 500000 ) ) != NULL );
  memset ( p2, 0, 500000 );
  assert ( ( p3 = (uint8_t*) HeapAlloc ( 500000 ) ) == NULL );
  assert ( HeapFree ( p2 ) );
  assert ( ( p2 = (uint8_t*) HeapAlloc ( 300000 ) ) != NULL );
  memset ( p2, 0, 300000 );
  assert ( HeapFree ( p0 ) );
  assert ( HeapFree ( p1 ) );
  HeapDone ( &pendingBlk );
  assert ( pendingBlk == 1 );

  HeapInit ( memPool, 2359296 );
  assert ( ( p0 = (uint8_t*) HeapAlloc ( 1000000 ) ) != NULL );
  memset ( p0, 0, 1000000 );
  assert ( ! HeapFree ( p0 + 1000 ) );
  HeapDone ( &pendingBlk );
  assert ( pendingBlk == 1 );
  
  printf("DONE\n");
  return 0;

}
#endif /* __PROGTEST__ */
