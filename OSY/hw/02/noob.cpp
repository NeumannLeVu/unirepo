#ifndef __PROGTEST__
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <cassert>
#include <cmath>
using namespace std;
#endif /* __PROGTEST__ */

struct Node {
  int size;
  bool is_free;
  Node *prev, *next;
};

Node *list[32];
int num_alloc = 0, size_mem;
uint8_t *start_Node;

void HeapInit( void * memPool, int memSize ) {
  start_Node = (uint8_t *) memPool;
  size_mem = memSize;
  num_alloc = 0;
  for(int i = 0; i < 32; i++) {
    if(list[i] != nullptr) {
      list[i]->is_free = true;
      list[i] = list[i]->next = list[i]->prev = nullptr;
    }
  }
  if(!memPool) {return;}

  Node *pointer = (Node *)(memPool);
  for (int i = 31; i > 5; --i) {
    int p = memSize >> i;
    if (p & 1) {
      pointer->size = i;
      pointer->prev = pointer->next = nullptr;
      pointer->is_free = true;
      list[i] = pointer;
      pointer = (Node *)((uint8_t *)pointer + (int) pow(2, i));
    }
  }
}

Node *seperate_node(int i) {
  Node *tmp = list[i];
  while (tmp->next) {tmp = tmp->next;}

  if (tmp->prev != nullptr) {tmp->prev->next = nullptr;}
  else {list[i] = nullptr;}
  tmp->is_free = false;
  tmp->next = tmp->prev = nullptr;
  return tmp;
}

void *pick(int i, int size_need) {
  if(list[i]->size == size_need) {return seperate_node(i) + 1;}
  int size_have = list[i]->size;

  while(size_have != size_need) {
    Node * first = seperate_node(size_have);
    --first->size;
    first->is_free = true;
    Node * sec = (Node *)((uint8_t *) first + (uint64_t) pow(2, first->size));
    sec->size = first->size;
    first->next = sec;
    sec->prev = first;
    sec->is_free = true;
    sec->next = nullptr;
    --size_have;
    list[size_have] = first;
  }
  return seperate_node(size_have) + 1;
}


void *HeapAlloc (int size) {
  int size_need = (int) ceil(log2(size + sizeof(Node)));
  if(size_need < 6) {size_need = 6;}
  for(int i = size_need; i < 32; i++) {
    if(list[i] != nullptr) {
      ++num_alloc;
      return pick(i,size_need);
    }
  }
  return nullptr;
}

Node *find_buddy(Node *head) {
  auto of = (uint8_t *) (head) - start_Node;
  auto buddy_of = of ^ ((uint64_t)pow(2, head->size));
  auto buddy = (Node *) (start_Node + buddy_of);

  if ((uint8_t * ) buddy < start_Node || (uint8_t *) buddy > (start_Node + size_mem)) {return nullptr;}
  if (!(buddy->is_free) || head->size != buddy->size) {return nullptr;}
  return buddy;
}

void add_free_mem(Node *head) {
  Node * tmp = list[(head->size)];

  if (tmp == nullptr) {
    head->is_free = true;
    head->next = head->prev = nullptr;
    list[head->size] = head;
    return;
  }

  while (true) {
    if (tmp->next == nullptr) {
      tmp->next = head;
      head->next = nullptr;
      head->prev = tmp;
      head->is_free = true;
      break;
    }
    tmp = tmp->next;
  }
}

void remove_buddy_from_list(Node *buddy) {
  Node *prev = buddy->prev, *next = buddy->next;
  
  if (buddy == list[buddy->size]) {list[buddy->size] = next;}
  if (prev) {prev->next = next;}
  if (next) {next->prev = prev;}
  buddy->next = buddy->prev = nullptr;
}

void remove(Node *head) {
  Node *buddy = find_buddy(head), *main;
  
  while(buddy) {
    remove_buddy_from_list(buddy);
    if (buddy < head) {main = buddy;}
    else {main = head;}
    ++main->size;
    main->is_free = true;
    head = main;
    buddy = find_buddy(main);
  }
  add_free_mem(head);
}

bool HeapFree(void *blk) {
  if(!blk) {return false;}
  Node *head = (Node *) blk - 1;

  if((uint8_t *) head < start_Node || ((uint8_t * ) blk >= (start_Node + size_mem))) {return false;}
  if(head->is_free || head->size <= 0 || head->next != nullptr || head->prev != nullptr) {return false;}
  remove(head);
  --num_alloc;
  return true;
}


void HeapDone(int  *pendingBlk) {
  *pendingBlk = num_alloc;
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