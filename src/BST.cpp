#include "BST.h"
#include <algorithm>
#include <limits>
#include <stdexcept>
#include <utility>
#include <tuple>
#include <vector>

BST::BST() : root(nullptr), nodeCount(0) {}
BST::~BST() { destroy(root); }
BST::BST(const BST& other) : root(clone(other.root)), nodeCount(other.nodeCount) {}
BST& BST::operator=(const BST& other) { if (this != &other) { BST copy(other); swap(copy); } return *this; }
BST::BST(BST&& other) noexcept : root(other.root), nodeCount(other.nodeCount) { other.root=nullptr; other.nodeCount=0; }
BST& BST::operator=(BST&& other) noexcept {
 if (this != &other) { destroy(root); root=other.root; nodeCount=other.nodeCount; other.root=nullptr; other.nodeCount=0; }
 return *this;
}
void BST::swap(BST& other) noexcept { std::swap(root,other.root); std::swap(nodeCount,other.nodeCount); }

void BST::destroy(Node* node)
{
 // Iterative post-order destruction avoids call-stack growth on a degenerate BST.
 std::vector<Node*> pending;
 if (node) pending.push_back(node);
 while (!pending.empty()) {
  Node* current=pending.back(); pending.pop_back();
  if (current->left) pending.push_back(current->left);
  if (current->right) pending.push_back(current->right);
  delete current;
 }
}
BST::Node* BST::clone(const Node* source) const
{
 if (!source) return nullptr;
 Node* copy=new Node{source->key,nullptr,nullptr};
 try {
  std::vector<std::pair<const Node*,Node*>> pending{{source,copy}};
  while (!pending.empty()) {
   auto item=pending.back(); pending.pop_back();
   const Node* from=item.first; Node* to=item.second;
   if (from->left) { to->left=new Node{from->left->key,nullptr,nullptr}; pending.push_back({from->left,to->left}); }
   if (from->right) { to->right=new Node{from->right->key,nullptr,nullptr}; pending.push_back({from->right,to->right}); }
  }
 } catch (...) { destroy(copy); throw; }
 return copy;
}
void BST::insert(int key) { insert(root,key); }
void BST::insert(Node*& node,int key)
{
 Node** link=&node;
 while (*link) {
  if (key==(*link)->key) return;
  link = key < (*link)->key ? &(*link)->left : &(*link)->right;
 }
 *link=new Node{key,nullptr,nullptr};
 ++nodeCount;
}
int BST::height() const { return height(root); }
int BST::height(const Node* node) const
{
 if (!node) return 0;
 int maximum=0;
 std::vector<std::pair<const Node*,int>> pending{{node,1}};
 while (!pending.empty()) {
  auto item=pending.back(); pending.pop_back();
  maximum=std::max(maximum,item.second);
  if (item.first->left) pending.push_back({item.first->left,item.second+1});
  if (item.first->right) pending.push_back({item.first->right,item.second+1});
 }
 return maximum;
}
int BST::size() const { return nodeCount; }
bool BST::empty() const { return root==nullptr; }
void BST::remove(int key) { remove(root,key); }
BST::Node* BST::findMin(Node* node) const { while (node->left) node=node->left; return node; }
void BST::remove(Node*& node,int key)
{
 Node** link=&node;
 while (*link && (*link)->key!=key)
  link = key < (*link)->key ? &(*link)->left : &(*link)->right;
 if (!*link) return;
 Node* target=*link;
 if (target->left && target->right) {
  Node** successorLink=&target->right;
  while ((*successorLink)->left) successorLink=&(*successorLink)->left;
  Node* successor=*successorLink;
  target->key=successor->key;
  *successorLink=successor->right;
  delete successor;
 } else {
  *link=target->left ? target->left : target->right;
  delete target;
 }
 --nodeCount;
}
bool BST::validateNode(const Node* node,long long lower,long long upper,int& count) const
{
 if (!node) return true;
 std::vector<std::tuple<const Node*,long long,long long>> pending{{node,lower,upper}};
 while (!pending.empty()) {
  auto item=pending.back(); pending.pop_back();
  const Node* current=std::get<0>(item);
  const long long lo=std::get<1>(item), hi=std::get<2>(item);
  if (current->key<=lo || current->key>=hi) return false;
  ++count;
  if (current->left) pending.push_back({current->left,lo,current->key});
  if (current->right) pending.push_back({current->right,current->key,hi});
 }
 return true;
}
bool BST::validateInvariants() const {
 int count=0;
 return validateNode(root,std::numeric_limits<long long>::lowest(),std::numeric_limits<long long>::max(),count) && count==nodeCount;
}

bool BST::contains(int key) const { const Node* p=root; while(p){ if(p->key==key)return true; p=key<p->key?p->left:p->right; } return false; }
