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
// struct to store block information
// in the beginning of each block
struct CBlockHeader {
    bool isFree;
    int size;
    CBlockHeader *address = nullptr, *next = nullptr;
};

// class to simulate a heap allocation and free
// using the buddy system
class CMemHandler {
    int heapDone = 0;
    uint8_t *startPtr, *endPtr;
    // table of free blocks
    CBlockHeader *tableOfFreeBlocks[TABLE_SIZE] = {nullptr};
public:
    CMemHandler() = default;
    
    void resettableOfFreeBlocks() {
      for (int i = 31; i >= 5; --i)
        tableOfFreeBlocks[i] = nullptr;
    }
    
    // heapInit
    void createMemSpace(void *memPool, int memSize) {
      resettableOfFreeBlocks();
      heapDone = 0;
      startPtr = (uint8_t*) memPool;
      uint8_t *blockPtr = startPtr;
      endPtr = startPtr + memSize;
      // split the memory size to exponents of two
      for (int i = 31; i >= 5; --i) {
        int power_of_two = memSize >> i;
        if (power_of_two & 1) {
          CBlockHeader *headerPtr = (CBlockHeader *) blockPtr;
          headerPtr->address = headerPtr;
          headerPtr->isFree = true;
          headerPtr->size = (int) pow(2, i);
          headerPtr->next = nullptr;
          tableOfFreeBlocks[i] = headerPtr;
          blockPtr += headerPtr->size;
        }
      }
    }
    
    // remove from table by the index (exponent of two)
    CBlockHeader *rmFromTableOfFreeBlocks(int i) {
      CBlockHeader *blockToRm = tableOfFreeBlocks[i];
      tableOfFreeBlocks[i] = blockToRm->next;
      blockToRm->next = nullptr;
      return blockToRm;
    }
    
    // remove from table by a pointer
    CBlockHeader *rmFromTableOfFreeBlocks(int i, CBlockHeader *buddy) {
      CBlockHeader *blockToRm = tableOfFreeBlocks[i];
      
      if(tableOfFreeBlocks[i] == buddy) {
        tableOfFreeBlocks[i] = buddy->next;
        buddy->next = nullptr;
        return buddy;
      }

      while(blockToRm) {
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

    // find the smallest free block that fit the size
    CBlockHeader *divideBlock(CBlockHeader *block, int pow) {
      int i = (int) log2(block->size);
      int halfSize = (block->size/2);
      CBlockHeader *secondBlock = (CBlockHeader *) (((uint8_t*) block) + halfSize);

      block->address = block;
      block->size = halfSize;
      block->next = nullptr;
      addToTableOfFreeBlocks(i-1, block);
      secondBlock->address = secondBlock;
      secondBlock->size = halfSize;
      secondBlock->isFree = true;
      secondBlock->next = nullptr;

      if (i-1 == pow) { return secondBlock; }
      return divideBlock(secondBlock, pow);
    }

    // heapAlloc
    void *allocMemSpace(int size) {
      if (size <= 0) {return (void*) nullptr;}
      size = size + sizeof(CBlockHeader);
      int pow = ceil(log2(size));
      CBlockHeader *blockToAlloc = nullptr;

      for (int i=pow; i <= 31; ++i) {
        if (tableOfFreeBlocks[i] != nullptr) {
          if (i == pow) { blockToAlloc = rmFromTableOfFreeBlocks(i); }
          else { blockToAlloc = divideBlock(rmFromTableOfFreeBlocks(i), pow); }
          blockToAlloc->isFree = false;
          break;
        }
      }
      // if a block is allocated, return the pointer to the beginning of usable space
      if (blockToAlloc) {
        blockToAlloc += 1;
        heapDone++;
      }
      return (void *) blockToAlloc;
    }

    bool checkValidHeader(CBlockHeader *header) {
      if (header == nullptr || header->address == nullptr || header != header->address || header->isFree == true) {return false;}
      ptrdiff_t diff = (uint8_t *) header - startPtr;
      return diff % header->size == 0 ? true : false;
    }

    CBlockHeader *findBuddy(CBlockHeader *block) {
      uint64_t offset = (uint64_t) block - (uint64_t) startPtr;
      uint64_t buddyOffset = offset ^ block->size;
      CBlockHeader* buddyBlock = (CBlockHeader*)(startPtr + buddyOffset);
      return ((uint8_t *)buddyBlock >= startPtr && (uint8_t *)buddyBlock - sizeof(CBlockHeader) - 1 <= endPtr) ? buddyBlock : nullptr; // ((uint8_t *)buddyBlock >= startPtr && (uint8_t *)buddyBlock <= endPtr) ? buddyBlock : nullptr;
    }

    // choose the left block to maintain the header
    CBlockHeader *mergeBlocks(CBlockHeader *block, CBlockHeader *blockBuddy) {
      CBlockHeader *ptr;
      if (block < blockBuddy) { ptr = block; blockBuddy->isFree = true; }
      else { ptr = blockBuddy; block->isFree = true; }
      ptr->size *= 2;
      return ptr;
    }

    bool freeMemSpaceRec(CBlockHeader * block) {
      if (!checkValidHeader(block)) {return false;}
      CBlockHeader *blockBuddy = findBuddy(block);

      if (blockBuddy == nullptr || blockBuddy->size != block->size || !blockBuddy->isFree) {
        block->isFree = true;
        int pow = (int) log2(block->size);
        addToTableOfFreeBlocks(pow, block);
        heapDone--;
        return true;
      }
      rmFromTableOfFreeBlocks((int)log2(blockBuddy->size), blockBuddy);
      CBlockHeader *mergedBlock = mergeBlocks(block, blockBuddy);
      mergedBlock->isFree = false;
      return freeMemSpaceRec(mergedBlock);
    }

    // heapFree
    bool freeMemSpace(void * blk) {
      if (blk == nullptr) {return false;}
      CBlockHeader * block = (CBlockHeader *) blk;
      block -= 1;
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
  return g_memHandler.freeMemSpace(blk);;
}
void   HeapDone    ( int  * pendingBlk ) {
  *pendingBlk = g_memHandler.getHeapDone();
}

#ifndef __PROGTEST__
int main ( void )
{
  uint8_t       * p0, *p1, *p2, *p3, *p4;
  int             pendingBlk;
  static uint8_t  memPool[3 * 1048576];
//  HeapInit ( memPool, 1060 );
//  assert ((p0 = (uint8_t*) HeapAlloc(40)) != NULL);
//  assert ((p1 = (uint8_t*) HeapAlloc(40)) != NULL);
//  assert ((p2 = (uint8_t*) HeapAlloc(40)) != NULL);
//  assert ((p4 = (uint8_t*) HeapAlloc(40)) != NULL);
//  assert (HeapAlloc(3000000000) == nullptr);
//  assert (HeapFree(p0));
//  HeapDone(&pendingBlk);
//  assert (pendingBlk == 3);
//  assert (!HeapFree(nullptr));
//  assert (!HeapFree(memPool+4096));
//  assert (!HeapFree(p2 + 50));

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


  return 0;
}
#endif /* __PROGTEST__ */

