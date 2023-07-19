#ifndef __PROGTEST__
#include <cassert>
#include <iostream>
#include <memory>
#include <limits>
#include <optional>
#include <algorithm>
#include <bitset>
#include <list>
#include <array>
#include <vector>
#include <deque>
#include <unordered_set>
#include <unordered_map>
#include <stack>
#include <queue>
#include <random>

#endif

// TODO implement

using sign_t = long long;

template < typename Product >
struct Bestsellers {
  // the number of product stored
  size_t m_size = 0;
  struct TNode {
    Product m_product; // product name
    size_t m_amount = 0; // product amount
    TNode *m_parent = nullptr;
    TNode *m_left = nullptr;
    TNode *m_right = nullptr;
    sign_t m_nodeDepth = 0; // node depth in the tree


    explicit TNode(Product pr)
      : m_product(std::move(pr)) {}
  };
  // root node
  TNode *m_root = nullptr;
  // store product name and shared pointer to the product
  std::unordered_map<Product, TNode*> productNames;



  // The total number of tracked products
  size_t products() const {
    return m_size;
  }

  TNode *insertToPosition(TNode *p) {
    TNode **node = &m_root;

    while(*node) {
      p->m_parent = *node;
      if (p->m_amount == (*node)->m_amount) {
        if (p->m_product < (*node)->m_product) {
          node = &(*node)->m_left;
        } else if (p->m_product > (*node)->m_product) {
          node = &(*node)->m_right;
        } else {
          throw std::invalid_argument("The product is to be inserted for the 2nd time");
        }
      } else if (p->m_amount < (*node)->m_amount) {
        node = &(*node)->m_left;
      } else {
        node = &(*node)->m_right;
      }
    }
    return *node = p;
  }

  sign_t nodeDepth(TNode *n) {
    if (n == nullptr)
      return 0;
    else
      return n->m_nodeDepth;
  }

  sign_t getSign(TNode *p) {
    sign_t depthDiff = nodeDepth(p->m_left) - nodeDepth(p->m_right);
    if (llabs(depthDiff) > 2) {
      std::cerr << p->m_product << std::endl;
      throw std::invalid_argument("Error in getSign: sub-node depths diff > 2");
    }
    return depthDiff;
  }

  void depthCorrection(TNode *n) {
    nodeDepth(n->m_right) > nodeDepth(n->m_left) ? n->m_nodeDepth = nodeDepth(n->m_right) + 1
                                                 : n->m_nodeDepth = nodeDepth((n->m_left)) + 1;
  }

  void leftRotation(TNode *p) {
    TNode *x = p, *y = x->m_right;
    x->m_right = y->m_left;
    y->m_left = x;
    if (x == m_root) m_root = y;
    y->m_parent = x->m_parent;
    x->m_parent = y;

    depthCorrection(x);
    depthCorrection(y);

    if (y->m_parent)
      y->m_parent->m_left = y;
    // todo child amount
    std::cout << "LEFT ROTATION done" << std::endl;
  }
  void rightLeftRotation(TNode *p) {
    TNode *x = p, *y = x->m_right;
    rightRotation(y);
    leftRotation(x);
  }
  void rightRotation(TNode *p) {
    TNode *x = p, *y = x->m_left;
    x->m_left = y->m_right;
    y->m_right = x;
    if (x == m_root) m_root = y;
    y->m_parent = x->m_parent;
    x->m_parent = y;

    depthCorrection(x);
    depthCorrection(y);

    if(y->m_parent)
      y->m_parent->m_right = y;
    // todo child amount
    std::cout << "RIGHT ROTATION done" << std::endl;
  }
  void leftRightRotation(TNode *p) {
    TNode *x = p, *y = x->m_left;
    leftRotation(y);
    rightRotation(x);
  }

  // TODO child sizes and amount
  void balance(TNode *p) {
    if (getSign(p) == 2) {
      if (getSign(p->m_left) == 1) {
        rightRotation(p);
      }
      else if (getSign(p->m_left) == -1) {
        leftRightRotation(p);
      }
      else {
        std::cerr << getSign(p->m_left) << std::endl;
        throw std::invalid_argument("Error in balance: node = -2");
      }
    }
    else if (getSign(p) == -2) {
      if (getSign(p->m_right) == -1) {
        leftRotation(p);
      }
      else if (getSign(p->m_right) == 1) {
        rightLeftRotation(p);
      }
      else {
        std::cerr << getSign(p->m_right) << std::endl;
        throw std::invalid_argument("Error in balance: node sign = 2");
      }
    }
    else {
      std::cerr << getSign(p) << std::endl;
      throw std::invalid_argument("Error in balance:");
    }
  }

  void del(TNode *p) {return;}
  // insert a product to the tree
  void insert(TNode *p) {
    m_size += 1;
    p->m_nodeDepth = 1;
    TNode *current = insertToPosition(p), *parent;
    productNames[p->m_product] = current;
    parent = current->m_parent;

    while(current != m_root) {
      // if parent depth right - depth left == 0
      if (getSign(parent) == 0) {
        break;
      }
      // update parent size
      parent->m_nodeDepth = current->m_nodeDepth + 1;
      // if parent depth right - depth left > 2
      if ((llabs(getSign(parent)) > 1)) {
        balance(parent);
      }
      current = parent;
      parent = current->m_parent;
    }

  }

  // Add a product
  void sell(const Product& p, size_t amount) {
    auto product = new TNode(p);

    // if already exists, must be updated
    // by deleting and reinserting
    if (productNames.count(p)) {
      amount = product->m_amount + amount;
      del(product);
      product = new TNode(p);
      product->m_amount = amount;
      insert(product);
    } else {
      // first node
      if(!m_root) {
        m_root = &(*product);
        m_root->m_amount = amount;
        m_root->m_nodeDepth = 1;
        productNames[p] = m_root;
        m_size += 1;
        return;
      }
      product->m_amount = amount;
      insert(product);
    }
  }

//  // The most sold product has rank 1
//  size_t rank(const Product& p) const;
//  const Product& product(size_t rank) const;
//
//  // How many copies of product with given rank were sold
//  size_t sold(size_t rank) const;
//  // The same but sum over interval of products (including from and to)
//  // It must hold: sold(x) == sold(x, x)
//  size_t sold(size_t from, size_t to) const;

  // Bonus only, ignore if you are not interested in bonus
  // The smallest (resp. largest) rank with sold(rank) == sold(r)
  size_t first_same(size_t r) const { return 0; }
  size_t last_same(size_t r) const { return 0; }
};

#ifndef __PROGTEST__

void test1() {
  Bestsellers<std::string> T;
  T.sell("coke", 32);
  T.sell("bread", 1);
  assert(T.products() == 2);
  T.sell("ham", 2);
  T.sell("mushrooms", 12);

  assert(T.products() == 4);
//  assert(T.rank("ham") == 3);
//  assert(T.rank("coke") == 1);
//  assert(T.sold(1, 3) == 46);
//  assert(T.product(2) == "mushrooms");

  T.sell("ham", 11);
  assert(T.products() == 4);
//  assert(T.product(2) == "ham");
//  assert(T.sold(2) == 13);
//  assert(T.sold(2, 2) == 13);
//  assert(T.sold(1, 2) == 45);
}

void test2() {
# define CATCH(expr) \
  try { expr; assert(0); } catch (const std::out_of_range&) { assert(1); };

  Bestsellers<std::string> T;
  T.sell("coke", 32);
  T.sell("bread", 1);

//  CATCH(T.rank("ham"));
//  CATCH(T.product(3));
//  CATCH(T.sold(0));
//  CATCH(T.sold(9));
//  CATCH(T.sold(0, 1));
//  CATCH(T.sold(3, 2));
//  CATCH(T.sold(1, 9));

#undef CATCH
}

int main() {
//  test1();
//  test2();
  Bestsellers<std::string> T;
  T.sell("50", 50);
  T.sell("25", 25);
  T.sell("12", 12);
  T.sell("20", 20);
  T.sell("8", 8);
  T.sell("15", 15);
  return 0;
}

#endif


