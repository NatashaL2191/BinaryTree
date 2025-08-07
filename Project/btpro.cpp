#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include <vector>
#include <map>
#include <algorithm>

using namespace std;

//--- For the items of each tree name------------------------------
class itemNode
{
public:
  string name;
  int count;
  itemNode *left, *right;

  itemNode() : name(""), count(0), left(nullptr), right(nullptr) {}

  itemNode(const string name, const int count)
  {
    this->name = name;
    this->count = count;
    left = right = nullptr;
  }
};

class itemTree
{
public:
  itemNode *root;

  itemTree(itemNode *rt = nullptr) : root(rt) {}

  void draw(string indent = "", char sign = ' ')
  {
    draw(indent, root, sign);
    cout << endl;
  }

  void draw(string indent, itemNode *tree, char sign = '>')
  {
    if (tree)
    {
      draw(indent + "   ", tree->right, ',');
      cout << indent + sign + "--" << tree->name << "(" << tree->count << ")" << endl;
      draw(indent + "   ", tree->left, '`');
    }
  }

  void traverse(char sep = ' ')
  {
    traverse(root, sep);
  }

  void traverse(itemNode *t, char sep = ' ')
  {
    // TODO:
    if(!t){
      return;
    }
    else{
      traverse(t->left, sep);
      cout << t->name << sep << endl;
      traverse(t->right, sep);
    }
    // traverse t in order
    // print t->name separated by sep
    
  }

  void inorder(itemNode *t, vector<string> &allitems)
  {
    // TODO:
    if (!t) {
        return;
    }
    else{
      inorder(t->left, allitems);
      cout << t->name << endl;
      allitems.push_back(t->name);
      inorder(t->right, allitems);
      
    }

    //  traverse t in order
    //  push_back t->name to allitems
    // used by item_before
  }

  void item_before(string &iname, string &tname)
  {
    itemNode *in = search(iname);
    vector<string> allitems;
    inorder(root, allitems);

    if (in && !allitems.empty())
    {
      int icount = 0;
      cout << tname << " before " << iname << " : ";
      for (auto &it : allitems)
      {
        if (it < iname)
        {
          cout << it << " ";
          icount++;
        }
      }
      cout << "(" << icount << ")" << endl;
    }
    else
    {
      cout << iname << "not found in " << tname << endl;
    }
  }

  itemNode *search(string &name)
  {
    return search(root, name);
  }
  
  itemNode *search(itemNode *t, string &name)
  {
    if (!t) return nullptr;
    if (t->name == name) return t;
    else if (name < t->name) return search(t->left, name);
    else return search(t->right, name);
  }
  

  int count_items()
  {
    return count_items(root);
  }

  int count_items(itemNode *t)
  {
    // TODO
    if (!t){
      return 0;
    }
    return count_items(t->left) + count_items(t->right) + 1;
  }

  void height_balance()
  {
    // TODO:
    int lefth = height(root->left);
    int righth = height (root->right);
    int dif = abs(lefth - righth);

    cout << "Left Height: " << lefth << ", Right Height: " << righth << ", Difference: " << dif;
    if(dif <= 1){
      cout << "Tree is balanced\n";
    }
    else{
      cout << "Tree is not balanced\n";
    }
    // height_balance: It finds whether a given tree (this tree) is height-balanced or not. In order to do that, you need to know
    // the height of left sub tree and then height of right sub tree. If their height difference’s absolute value is more
    // than 1, then we say the tree is imbalanced. In this assignment, a tree with 1 node, will be considered as height
    // 1, and a tree with no node will be considered as height 0.
    // - Example:  will print, left height 2, right height 4, difference 2, not balanced
  }
  int height(itemNode *t)
  {
    if (t)
    {
      return 1 + max(height(t->left), height(t->right));
    }
    else
    {
      return 0;
    }
  }

  void insert(string name, int count)
  {
    root = insert(root, name, count);
  }

  itemNode *insert(itemNode *node, string name, int count)
  {
    if (node == nullptr)
    {
      return new itemNode(name, count);
    }
    if (name < node->name)
    {
      node->left = insert(node->left, name, count);
    }
    else if (name > node->name)
    {
      node->right = insert(node->right, name, count);
    }
    return node;
  }
};

//----- For tree names --------------------------------------
class treeNameNode
{
public:
  string treeName;
  treeNameNode *left, *right;
  itemTree *theTree;

  treeNameNode() : treeName(""), left(nullptr), right(nullptr), theTree(nullptr) {}
  treeNameNode(string &name) : treeName(name), left(nullptr), right(nullptr), theTree(nullptr) {}
  treeNameNode(string &name, itemTree *it) : treeName(name), left(nullptr), right(nullptr), theTree(it) {}
};

class nameTree
{
public:
  treeNameNode *root;

  nameTree(treeNameNode *rt = nullptr) : root(rt) {}

  void draw()
  {
    draw("", root);
    cout << endl;
  }

  void draw(string indent, treeNameNode *tree, char sign = ' ')
  {
    if (tree)
    {
      draw(indent + "   ", tree->right, ',');
      cout << indent + sign + "**" << tree->treeName << endl;
      tree->theTree->draw(indent + "   |", '>');
      draw(indent + "   ", tree->left, '`');
    }
  }

  void traverse_in_traverse(char sep = ' ')
  {
    traverse_names(root, sep);
    cout << endl;
    traverse_items(root, sep);
    cout << endl;
  }

  void traverse_names(char sep = ' ')
  {
    traverse_names(root, sep);
  }
  void traverse_names(treeNameNode *tree, char sep = ' ')
  {
    if (tree)
    {
      traverse_names(tree->left);
      cout << tree->treeName << sep;
      traverse_names(tree->right);
    }
  }

  void travers_items(char sep = ' ')
  {
    traverse_items(root, sep);
  }
  void traverse_items(treeNameNode *tree, char sep = ' ')
  {
    if (tree)
    {
      traverse_items(tree->left);

      cout << "***" << tree->treeName << "***" << endl;
      tree->theTree->traverse();
      cout << endl;

      traverse_items(tree->right);
    }
  }

  itemTree *search_tname(treeNameNode *tree, string &name)
  {
    if (tree)
    {
      if (name == tree->treeName)
      {
        return tree->theTree;
      }
      else if (name < tree->treeName)
      {
        return search_tname(tree->left, name);
      }
      else
      {
        return search_tname(tree->right, name);
      }
    }
    return nullptr;
  }

  bool search(string &tname, string &iname)
  {
    itemTree *it = search_tname(root, tname);
    if (it)
    {
      itemNode *in = it->search(iname);
      if (in)
      {
        cout << in->count << " " << in->name << " found in " << tname << endl;
        return true;
      }
      else
      {
        cout << iname << " not found in " << tname << endl;
        return false;
      }
    }
    else
    {
      cout << tname << " does not exist" << endl;
      return false;
    }
  }

  int count_items(string &tname)
  {
    int nitems = 0;
    itemTree *it = search_tname(root, tname);
    if (it)
    {
      nitems = it->count_items();
      cout << tname << " count " << nitems << endl;
    }
    else
    {
      cout << tname << " does not exist" << endl;
    }
    return nitems;
  }

  void it_hbalance(string &tname)
  {
    itemTree *it = search_tname(root, tname);
    if (it)
    {
      cout << tname << ": ";
      it->height_balance();
    }
    else
    {
      cout << tname << " does not exist" << endl;
    }
  }

  void item_before(string &tname, string &iname)
  {
    itemTree *it = search_tname(root, tname);
    if (it)
    {
      it->item_before(iname, tname);
    }
    else
    {
      cout << tname << " does not exist" << endl;
    }
  }

  void insert(string name, itemTree *it = nullptr)
  {
    root = insert(root, name, it);
  }

  treeNameNode *insert(treeNameNode *node, string name, itemTree *it = nullptr)
  {
    if (node == nullptr)
    {
      return new treeNameNode(name, it);
    }
    if (name < node->treeName)
    {
      node->left = insert(node->left, name, it);
    }
    else if (name > node->treeName)
    {
      node->right = insert(node->right, name, it);
    }
    return node;
  }

  void parse_query(string &q)
  {
    string cmd;
    istringstream iss(q);
    iss >> cmd;
    string tname, iname;
    int icount;

    if (cmd == "search") // search animal cat
    {
      iss >> tname >> iname;
      search(tname, iname);
    }
    else if (cmd == "count") // count fruit
    {
      iss >> tname;
      count_items(tname);
    }
    else if (cmd == "height_balance") // height_balance fish
    {
      iss >> tname;
      it_hbalance(tname);
    }
    else if (cmd == "item_before") // item_before animal deer
    {
      iss >> tname >> iname;
      item_before(tname, iname);
    }
    else
    {
      cout << "Unknown query " << q << endl;
    }
  }
};

//---utility functions--------
string remove_line_endings(const string &str)
{
  string result = str;
  result.erase(remove_if(result.begin(), result.end(), [](char c)
                         { return c == '\r'; }),
               result.end());
  return result;
}

//---main function------------
int main()
{
  //======= 1. read the information file
  ifstream inputFile("in.txt"); // Open the file
  if (!inputFile.is_open())
  { // Check if the file was successfully opened
    cerr << "Error: Could not open the file." << endl;
    return 1;
  }
  int ntreenames, ntotalitems, nqueries;
  inputFile >> ntreenames >> ntotalitems >> nqueries;

  cout << "Number of tree names: " << ntreenames << endl;
  cout << "Total number of items: " << ntotalitems << endl;
  cout << "Number of queries: " << nqueries << endl;

  vector<string> treenames, queries;
  vector<string> tninics; // treename itemname itemcount

  string treename, line;
  for (size_t i = 0; i < ntreenames; i++)
  {
    inputFile >> treename;
    treenames.push_back(treename);
  }

  cout << endl;
  cout << ntreenames << " tree names:" << endl;
  for (string tn : treenames)
    cout << tn << endl;
  cout << endl;

  for (size_t i = 0; i < ntotalitems; i++)
  {
    getline(inputFile, line);
    line = remove_line_endings(line);
    if (line == "")
    {
      --i;
      continue;
    }

    tninics.push_back(line);
  }

  for (size_t i = 0; i < nqueries; i++)
  {
    getline(inputFile, line);
    remove_line_endings(line);
    if (line == "")
    {
      --i;
      continue;
    }

    queries.push_back(line);
  }
  inputFile.close(); // Close the file

  //======2. build itemTrees
  map<string, itemTree> name2itemTree;
  for (auto tn : treenames)
  {
    name2itemTree.insert({tn, itemTree()});
  }

  for (auto tninic : tninics)
  {
    string itemname;
    int itemcount;
    istringstream iss(tninic);
    iss >> treename >> itemname >> itemcount;

    name2itemTree[treename].insert(itemname, itemcount);
  }

  for (auto tn : treenames)
  {
    cout << tn << " tree" << endl;
    name2itemTree[tn].draw();
    cout << endl;
  }

  //======3. build the nameTree
  nameTree nT = nameTree();
  for (string tn : treenames)
  {
    nT.insert(tn, &name2itemTree[tn]);
  }
  cout << "The nameTree:" << endl;
  nT.draw();
  cout << endl;

  // TODO:============================
  cout << "== 1. traverse in traverse ==" << endl;
  nT.traverse_in_traverse();

  cout << "=== 2. parse queries ==" << endl;
  for (auto &q : queries)
  {
    nT.parse_query(q);
  }

  //==================================

  return 0;
}