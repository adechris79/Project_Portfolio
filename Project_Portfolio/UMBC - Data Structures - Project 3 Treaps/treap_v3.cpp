// CMSC 341 - Fall 2019 - Project 3
// Author: Christopher Marron
// File: treap.cpp

using namespace std ;

#include "treap.h"


Treap::Treap() {
  _nptr = nullptr ;
}


Treap::Treap(const Treap& other) {

  if (!other.empty()){
    
    // dynamically allocate current node
    _nptr = new TreapNode(other._nptr->_data,other._nptr->_pri);

    // recursively deep copy left then right subtreaps
    _nptr -> _left = Treap(other._nptr->_left);
    _nptr -> _right = Treap(other._nptr->_right);
  }
}


Treap::~Treap() {

  // recursive destruction
  delete _nptr->_left;
  delete _nptr->_right;

  delete _nptr;

  _nptr = nullptr;
}


const Treap& Treap::operator=(const Treap& rhs) {

  if (this != &rhs && !rhs.empty()){
    if (_nptr) delete _nptr;

    // dynamically allocate current node
    _nptr = new TreapNode(rhs._nptr->_data,rhs._nptr->_pri);

    // recursively deep copy left then right subtreaps
    _nptr -> _left = Treap(rhs._nptr->_left);
    _nptr -> _right = Treap(rhs._nptr->_right);
  }
  return *this;
}


// Return -1 if the treap is empty; otherwise, return value in _height.
int Treap::height() const {
  return _nptr ? _nptr->_height : -1 ;
}


// Return the priority of the root node of a Treap.
// Note: numeric_limits<priority_t>::min() returns the minimum value
// of the priority type.  We will only use int priorities, so this is
// the minimum integer value.
priority_t Treap::priority() const {
  return _nptr ? _nptr->_pri : numeric_limits<priority_t>::min() ;
}


const data_t* Treap::find(const data_t& x) {

  if ( empty() ) {
    return nullptr;
  }

  // return pointer to %data if x is found
  if (_nptr -> _data == x){
    return &(_nptr -> _data);
  }

  // recursively search right
  if (_nptr->_data < x) {
    cout << "find right\n";
    _nptr->_right.find(x) ;

  }
  // recursively search left
  else if (x < _nptr->_data ) {
    cout << "find left\n";
    _nptr->_left.find(x) ;

  }
  return nullptr;
}


// Inorder traversal.  Recommend you NOT change this!!!
void Treap::inorder() {

  if ( empty() ) return ;

  cout << "(" ;
  _nptr->_left.inorder() ;

  cout << _nptr->_data << ":" << priority() << ":" << height() ;

  _nptr->_right.inorder() ;
  cout << ")" ;
  
  return ;
}


// Used for debugging and grading.  Interprets the characters in
// position[] as directions in the tree.  E.g., "RLR" means, "starting
// from root, go right, then left, then right."  If position[] is an
// empty string, then it just locats the value a the root.
// See project description for details.
bool Treap::locate (const char position[], data_t& x, priority_t& p, int& h, int offset) {
  
  if (_nptr == nullptr) return false ;
  
  if (position[offset] == '\0') {
    x = _nptr->_data ;
    p = _nptr->_pri ;
    h = _nptr->_height ;
    return true ;
  }
  
  if (position[offset] == 'L') {
    return _nptr->_left.locate(position, x, p, h, offset+1) ;
  }
  
  if (position[offset] == 'R') {
    return _nptr->_right.locate(position, x, p, h, offset+1) ;
  }
  
  cerr << "Bad position character!\n" ;
  exit(17) ;
  
  return false ; 
}


// Basic BST insertion.  Does not allow duplicate values.
//
// Complete this function to do Treap insertion.
//
void Treap::insert(const data_t& x, const priority_t& p) {

  if(find(x)) return;
  
  if ( empty() ) {
    _nptr = new TreapNode(x, p) ;
  }
  
  if (_nptr->_data < x) { 
    _nptr->_right.insert(x, p);

  } else if (x < _nptr->_data ) {
    _nptr->_left.insert(x, p);
  }
  
  // perform left rotation if right child has greater priority than current node
  if(priority() < _nptr -> _right.priority())
    rotateLeft();

  // perform right rotation if left child has greater priority than current node
  if(priority() < _nptr -> _left.priority())
    rotateRight();
 
  // update heights
  int leftHeight = _nptr->_left.height();
  int rightHeight = _nptr->_right.height();
  _nptr->_height = 1 + ( leftHeight > rightHeight ? leftHeight : rightHeight );
  
}

bool Treap::remove(const data_t& x) {
  
  if ( empty() ) return false;
  // exit case 1: x is not found, search has extended past leaves

  // search right if current node's data is less than x
  if (_nptr->_data < x){

    // update heights if x is found and removed
    if (_nptr->_right.remove(x)){

      int leftHeight = _nptr->_left.height();
      int rightHeight = _nptr->_right.height();

      // height is set to the taller of the removed node's children after being removed
      if (leftHeight > 0 || rightHeight > 0)
	      _nptr->_height = ( leftHeight > rightHeight ? leftHeight : rightHeight ) - 1;
    }
      
  } else if (_nptr->_data > x){

    // update heights if x is found and removed
    if (_nptr->_left.remove(x)){

      int leftHeight = _nptr->_left.height();
      int rightHeight = _nptr->_right.height();

      // height is set to the taller of the removed node's children after being removed
      if (leftHeight > 0 || rightHeight > 0)
	      _nptr->_height = ( leftHeight > rightHeight ? leftHeight : rightHeight ) - 1;
    }

  } else { // x is found

    // set x node's priority to minimum
    _nptr -> _pri = numeric_limits<priority_t>::min();
    
    // simply remove x node if it is a leaf
    if( _nptr->_right.empty() && _nptr->_left.empty()){

      cout << "REMOVING " << _nptr->_data << std::endl;

      delete _nptr;
      _nptr = nullptr;
    }

    // perform rotations to sort around non-leaves
    if(_nptr){

      if(priority() < _nptr -> _right.priority()){

	      rotateLeft();
	      _nptr->_left.remove(x);
      }

      if(priority() < _nptr -> _left.priority()){

	      rotateRight();
	      _nptr->_right.remove(x);	
      }

    } else return true;
    // exit case 2: x has been found and removed
  }
}


// Treap::dump() just calls TreapNode::dump()
void Treap::dump() {
  if ( !empty() ) _nptr->dump() ;
}


void Treap::rotateRight(){

  // track old root
  TreapNode* prevRoot = _nptr;


  // Perform rotation:
  // -----------------

  // placehold old right-child of new root
  TreapNode* temp = _nptr->_left._nptr->_right._nptr;

  // old root is new right-child of new root
  _nptr->_left._nptr->_right._nptr = _nptr;

  // new root is left-child of old root
  _nptr = _nptr->_left._nptr;

  // assign placeholder to freed left-child of old root
  prevRoot->_left._nptr = temp;

  // -----------------  

  // update heights
  int leftHeight = _nptr->_left.height();
  int rightHeight = _nptr->_right.height();

  _nptr->_height = 1 + ( leftHeight > rightHeight ? leftHeight : rightHeight );
  
  leftHeight = prevRoot->_left.height();
  rightHeight = prevRoot->_right.height();

  if (leftHeight >= 0 || rightHeight >= 0)
    prevRoot->_height = 1 + ( leftHeight > rightHeight ? leftHeight : rightHeight );
}


void Treap::rotateLeft(){
  
  // track old root
  TreapNode* prevRoot = _nptr;


  // Perform rotation:
  // -----------------

  // placehold old left-child of new root
  TreapNode* temp = _nptr->_right._nptr->_left._nptr;

  // left-child of new root is old root
  _nptr->_right._nptr->_left._nptr = _nptr;

  // new root is right-child of old root
  _nptr = _nptr->_right._nptr;
  
  // assign placeholder to freed right-child of old root
  prevRoot->_right._nptr = temp;

  // -----------------  

  // update heights
  int leftHeight = _nptr->_left.height();
  int rightHeight = _nptr->_right.height();

  _nptr->_height = 1 + ( leftHeight > rightHeight ? leftHeight : rightHeight );
  
  leftHeight = prevRoot->_left.height();
  rightHeight = prevRoot->_right.height();

  if (leftHeight >= 0 || rightHeight >= 0)
    prevRoot->_height = 1 + ( leftHeight > rightHeight ? leftHeight : rightHeight );
}


ostream& operator<< (ostream& os, const Treap& T) {
  os << T._nptr ; 
  return os ;
}

  
TreapNode::TreapNode() : _height(0) {
  // Empty constructor body
}


TreapNode::TreapNode(const data_t& x, const priority_t& p) 
  : _data(x), _pri(p), _height(0) { 
  // Empty constructor body
}


TreapNode::~TreapNode() {
  // Empty destructor
  // Retained for debugging
}


// Dump the contents of a node
void TreapNode::dump() {
  cout << "===== TreapNode::dump()\n" ;
  cout << "      this = " << this << endl ; 
  cout << "      left = " << _left << endl ; 
  cout << "      right= " << _right << endl ; 
  cout << "      data = " << _data << endl ;
  cout << "      height = " << _height << endl ;
  _left.dump() ;
  _right.dump() ;
}