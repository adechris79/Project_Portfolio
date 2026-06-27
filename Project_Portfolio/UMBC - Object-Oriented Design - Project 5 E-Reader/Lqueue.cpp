//Title: Lqueue.cpp
//Author: Jeremy Dixon
//Term: Spring 2019
//Description: This is the CPP file for the templated class Lqueue
#include <string>
#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;


template <class T> // node template definitions
class Node {

public:
  Node( const T& data ); //Node Constructor
  T& GetData(); //Node Data Getter
  void SetData( const T& data ); //Node Data Setter
  Node<T>* GetNext(); //Node m_next getter
  void SetNext( Node<T>* next ); //Node m_next setter

private:
  T m_data; //Holds templated data
  Node<T>* m_next; //Pointer to next node
};

template <class T>
Node<T>::Node( const T& data ) {
   m_data = data;
   m_next = nullptr;
}

template <class T>
T& Node<T>::GetData() {
   return m_data;
}

template <class T>
void Node<T>::SetData( const T& data ) {
   m_data = data;
}

template <class T>
Node<T>* Node<T>::GetNext() {
   return m_next;
}

template <class T>
void Node<T>::SetNext( Node<T>* next ) {
   m_next = next;
}


template <class T> // Lqueue template header declarations
class Lqueue {

 public:
  // Name: Lqueue() (Linked List Queue) - Default Constructor
  // Desc: Used to build a new linked queue (as a linked list)
  // Preconditions: None
  // Postconditions: Creates a new lqueue where m_head and m_tail point to nullptr
  Lqueue();

  // Name: ~Lqueue() - Destructor
  // Desc: Used to destruct a Lqueue
  // Preconditions: There is an existing lqueue with at least one node
  // Postconditions: An lqueue is deallocated (including dynamically allocated nodes)
  //                 to have no memory leaks!
  ~Lqueue();

  // Name: Lqueue (Copy Constructor)
  // Preconditions: Creates a copy of existing LQueue
  //                Requires a Lqueue
  // Postconditions: Copy of existing Lqueue
  Lqueue(const Lqueue&);

  // Name: operator= (Overloaded Assignment Operator)
  // Preconditions: Copies an Lqueue into an existing Lqueue
  //                Requires a Lqueue
  // Postconditions: Copy of existing Lqueue
  Lqueue<T>& operator= (const Lqueue&);

  // Name: Push
  // Preconditions: Takes in data. Creates new node. 
  //                Requires a Lqueue
  // Postconditions: If the bool = true, adds to front else adds a new node to the
  //                 end of the lqueue.
  void Push(const T&, bool);

  // Name: Pop
  // Preconditions: Lqueue with at least one node. 
  // Postconditions: Removes first node in the lqueue, returns data from first node.
  T Pop();

  // Name: Display
  // Preconditions: Outputs the lqueue.
  // Postconditions: Displays the data in each node of lqueue
  void Display();

  // Name: Front
  // Preconditions: Requires a populated lqueue
  // Postconditions: Returns whatever data is in front 
  T Front();

  // Name: IsEmpty
  // Preconditions: Requires a lqueue
  // Postconditions: Returns if the lqueue is empty.
  bool IsEmpty();

  // Name: GetSize
  // Preconditions: Requires a lqueue
  // Postconditions: Returns m_size
  int GetSize();

  // Name: Swap(int)
  // Preconditions: Requires a lqueue
  // Postconditions: Swaps the nodes at the index with the node prior to it.
  void Swap(int);

  // Name: Clear
  // Preconditions: Requires a lqueue
  // Postconditions: Removes all nodes in a lqueue
  void Clear();

  // Name: TestHeadTail() (Optional test function)
  // Preconditions: Requires a lqueue
  // Postconditions: Returns the value of the head and the tail (used for main below)
  void TestHeadTail();

  // Name: operator<< (Overloaded << operator)
  // Preconditions: Requires a lqueue
  // Postconditions: Returns an ostream with the data from each node on different line
  template <class U>
  friend ostream& operator<<(ostream& output, const Lqueue<U>&);

  //Name: Overloaded [] operator
  //Precondition: Existing Lqueue
  //Postcondition: Returns object from Lqueue using []
  T& operator[] (int x);//Overloaded [] operator to pull data from Lqueue

private:
  Node <T> *m_head; //Node pointer for the head
  Node <T> *m_tail; //Node pointer for the tail
  int m_size; //Number of nodes in queue
};


//*****************************************************************
//Implement Lqueue here

// Name: Lqueue() (Linked List Queue) - Default Constructor
// Desc: Used to build a new linked queue (as a linked list)
// Preconditions: None
// Postconditions: Creates a new lqueue where m_head and m_tail point to nullptr
template <class T>
Lqueue<T>::Lqueue(){
  m_head = nullptr;
  m_tail = nullptr;
  m_size = 0;
}


// Name: ~Lqueue() - Destructor
// Desc: Used to destruct a Lqueue
// Preconditions: There is an existing lqueue with at least one node
// Postconditions: An lqueue is deallocated (including dynamically allocated nodes)
//                 to have no memory leaks!
template <class T>
Lqueue<T>::~Lqueue(){Clear();}


// Name: Lqueue (Copy Constructor)
// Preconditions: Creates a copy of existing LQueue
//                Requires a Lqueue
// Postconditions: Copy of existing Lqueue
template <class T>
Lqueue<T>::Lqueue(const Lqueue& myLqueue){

  // cannot run IsEmpty() on const object
  if(myLqueue.GetSize() > 0){

    // deep copy m_head from myLqueue
    m_head = new Node<T>(myLqueue.m_head -> GetData());
    Node<T>* currCopy = m_head;
    
    // goes from second node in myLqueue to final node
    for(Node<T>* curr = myLqueue.m_head -> GetNext();
	      curr != nullptr; curr = curr -> GetNext()){
      
      // creates a deep copy of the next node in myLqueue
      // and assigns it to m_next of currCopy
      currCopy -> SetNext( new Node<T>(curr -> GetData()) );
      currCopy = currCopy -> GetNext();
      // iterate with myLqueue
    }

    // currCopy has now been incremented all the way to myLqueue.m_tail
    m_tail = currCopy;
    m_size = myLqueue.m_size;

  }

  // if myLqueue is empty, just construct a default Lqueue
  else{
    m_head = nullptr;
    m_tail = nullptr;
    m_size = 0;
  }

}


// Name: operator= (Overloaded Assignment Operator)
// Preconditions: Copies an Lqueue into an existing Lqueue
//                Requires a Lqueue
// Postconditions: Copy of existing Lqueue
template <class T>
Lqueue<T>& Lqueue<T>::operator= (const Lqueue& myLqueue){

  // cannot run IsEmpty() on const object
  if(this != &myLqueue && myLqueue.m_size > 0){

    // clear current contents of the Lqueue object we are assigning
    Clear();

    // implementation is identical to copy constructor

    m_head = new Node<T>(myLqueue.m_head -> GetData());
    Node<T>* currCopy = m_head;

    for(Node<T>* curr = myLqueue.m_head -> GetNext();
	      curr != nullptr; curr = curr -> GetNext()){
      
      currCopy -> SetNext( new Node<T>(curr -> GetData()) );
      currCopy = currCopy -> GetNext();

    }

    m_tail = currCopy;
    m_size = myLqueue.m_size;

  }

// returns original Lqueue if conditions were not fulfilled
// i.e. returns itself if myLqueue is itself or a default Lqueue
return *this;

}


// Name: Push
// Preconditions: Takes in data. Creates new node.
//                Requires a Lqueue
// Postconditions: If the bool = false, adds to front else adds a new node to the
//                 end of the lqueue.
template <class T>
void Lqueue<T>::Push(const T& data, bool lessThanHead){
  
  Node<T>* newNode = new Node<T>(data);

  if(IsEmpty()){
    m_head = newNode;
    m_tail = newNode;
  }

  // appends node to front if it is greater than m_head
  else if(not lessThanHead){
    newNode -> SetNext( m_head );
    m_head = newNode;
  }

  // otherwise appends to end
  else{
    m_tail -> SetNext( newNode );
    m_tail = newNode;
  }

  m_size++;

}


// Name: Pop
// Preconditions: Lqueue with at least one node.
// Postconditions: Removes first node in the lqueue, returns data from first node.
// was not necessary for EReader, so added custom function Read() to utilize
template <class T>
T Lqueue<T>::Pop(){
  
  Node<T>* newHead = m_head -> GetNext();
  T headData = m_head -> GetData();
  
  // the second node is the new m_head after the first node is popped
  delete m_head;
  m_head = newHead;
  
  m_size--;
  return headData;

}


// Name: Display
// Preconditions: Outputs the lqueue.
// Postconditions: Displays the data in each node of lqueue
template <class T>
void Lqueue<T>::Display(){

  cout << "Display(): Displaying data..." << endl;
  
  // I intended to use Display() for my overloaded <<, but helper functions
  // cannot be used on const paramters

  // However, I did realize I could use the overloaded << in Display()
  // Yay reusability!
  cout << *this;
  
  /*
  int index = 1;
  // outputs data as with corresponding index
  for(Node<T>* curr = m_head; curr != nullptr; curr = curr -> GetNext()){
    cout << setw(4) << index++ << ".";
    cout << curr -> GetData() << endl;
    }
  */
}


// Name: Front
// Preconditions: Requires a populated lqueue
// Postconditions: Returns whatever data is in front
template <class T>
T Lqueue<T>::Front(){return m_head -> GetData();}


// Name: IsEmpty
// Preconditions: Requires a lqueue
// Postconditions: Returns true if the lqueue is empty.
template <class T>
bool Lqueue<T>::IsEmpty(){return m_head == nullptr;}


// Name: GetSize
// Preconditions: Requires a lqueue
// Postconditions: Returns m_size
template <class T>
int Lqueue<T>::GetSize(){return m_size;}


// Name: Swap(int)
// Preconditions: Requires a lqueue
// Postconditions: Swaps the nodes at the index with the node prior to it.
template <class T>
void Lqueue<T>::Swap(int index){

  if(IsEmpty())
    cout << "Swap(): Readlist is empty. Nothing to Swap()" << endl;

  else if(index < 0 || index > m_size - 1)
    cout << "Swap(): Index is out of range" << endl;
  
  // swapping the second index (index = 1) is a special case
  // there are not two nodes before index 1 as is required
  // by the else case
  else if(index == 1){

    Node<T>* second = m_head -> GetNext();
    Node<T>* third = second -> GetNext();

    // point the first node at the third instead of the second node
    m_head -> SetNext( third );

    // point the second node at the old m_head
    second -> SetNext( m_head );

    m_head = second;
    
    // another special case: only two queued nodes
    if(m_size == 2)
      m_tail = m_head -> GetNext();

  }
  
  else{
    Node<T>* twoBefore = m_head; // will point at node two nodes before target
    Node<T>* oneBefore = m_head; // will point at node beofre target
    Node<T>* target = m_head -> GetNext(); // will point at the indexed node
    
    // increments target, oneBefore, and two before until target is the node
    // at the passed index
    for(int i = 0; i < index - 1; i++){
      
      // twoBefore points to oneBefore before oneBefore is incremented
      twoBefore = oneBefore;
      
      // oneBefore points to the node before target
      oneBefore = oneBefore -> GetNext();
      target = target -> GetNext();

    }
    
    // switches target with the node before it
    oneBefore -> SetNext( target -> GetNext() );
    target -> SetNext( oneBefore );
    twoBefore -> SetNext( target );

    // special case: swapping second-to-last node
    if(index == m_size - 1)
      m_tail = oneBefore;
  }

}


// Name: Clear
// Preconditions: Requires a lqueue
// Postconditions: Removes all nodes in a lqueue
template <class T>
void Lqueue<T>::Clear(){
  
  // cout << "destructor" << endl; // RULE OF THREE
  
  Node<T>* curr = m_head;
  
  // deallocate each node until m_size is 0
  while(m_size-- > 0){
    
    Node<T>* next = curr -> GetNext();
    delete curr;
    curr = next;

  }

  m_head = nullptr;
  m_tail = nullptr;
  
}


// Name: TestHeadTail() (Optional test function)
// Preconditions: Requires a lqueue
// Postconditions: Returns the value of the head and the tail (used for main below)
template <class T>
void Lqueue<T>::TestHeadTail(){
  cout << "Head: " << m_head -> GetData() << "\t Tail: " << m_tail -> GetData() << endl;
}


// Name: operator<< (Overloaded << operator)
// Preconditions: Requires a lqueue
// Postconditions: Returns an ostream with the data from each node on different line
template <class U>
ostream& operator<<(ostream& output, const Lqueue<U>& myLqueue){

  //myLqueue.Display();
  // would have done this if myLqueue weren't constant
  // reused the << overload in Display() instead

  if(myLqueue.m_size > 0){

    int index = 1;

    // display index and data for each node
    for(Node<U>* curr = myLqueue.m_head; curr != nullptr; curr = curr -> GetNext()){

      output << setw(4) << index++ << ". ";
      output << curr -> GetData() << endl;

    }

  }else
    output << "Overloaded <<: Readlist is empty" << endl;
  
  return output;

}


//Name: Overloaded [] operator
//Precondition: Existing Lqueue
//Postcondition: Returns object from Lqueue using []
template <class T>
T& Lqueue<T>::operator[] (int x){//Overloaded [] operator to pull data from Lqueue

  if(IsEmpty()){

    T mt;
    return mt;

  }

  Node<T>* target = m_head;
  
  // increments to node at index x
  for(int i = 0; i < x; i++)
    target = target -> GetNext();
  
  return target -> GetData(); // return data from that node
}

      
//****************************************************************
// To test just Lqueue follow these instructions:
//   1.  mv Lqueue.h Lqueue.cpp
//   2.  Uncomment out int main below
//   3.  make Lqueue
//   4.  ./Lqueue (try valgrind too!)

/*
int main () {
  //Test 1 - Default Constructor and Push
  cout << "Test 1 - Default Constructor and Push Running" << endl;
  //Test Default Constructor
  Lqueue <int> newLQ1;
  //Push 4 nodes into Lqueue
  newLQ1.Push(10, 1);
  newLQ1.Push(11, 1);
  newLQ1.Push(12, 1);
  newLQ1.Push(13, 1);
  cout << endl;
  
  //Test 1.5 - RULE OF THREE
  cout << "Test 1.5 - RULE OF THREE BITCHES" << endl;
  Lqueue <int> newLQ2 = newLQ1;
  Lqueue<int> newLQ3(newLQ2);
  newLQ3=newLQ2;
}
  /*
  //Test 2 - Copy Constructor and Assignment Operator
  cout << "Test 2 - Copy Constructor and Assignment Operator Running" << endl;
  //Test Copy constructor
  Lqueue <int> newLQ2(newLQ1);
  //Test Overloaded Assignment Operator
  Lqueue <int> newLQ3;
  newLQ3 = newLQ1;
  cout << endl;

  //Test 3 - Test Display and Overloaded <<
  cout << "Test 3 - Display and Overloaded << Running" << endl;
  cout << "newLQ1" << endl;
  newLQ1.Display();
  cout << "newLQ2" << endl;
  newLQ2.Display();
  cout << "newLQ3" << endl;
  newLQ3.Display();
  cout << "newLQ1" << endl;
  cout << newLQ1;
  cout << "newLQ2" << endl;
  cout << newLQ2;
  cout << "newLQ3" << endl;
  cout << newLQ3;
  cout << endl;
    
  //Test 4 - Test Front and Pop
  cout << "Test 4 - Front and Pop Running" << endl;
  //Test Front()
  cout << "Testing Front - Output 10" << endl;
  //cout << newLQ1.Front() << endl;
  //Test Pop with Display of Pop
  cout << "Popping one node and displaying it" << endl;
  //cout << newLQ1.Pop() << endl;
  //Test Pop with Display of Pop
  cout << "Popping one node and displaying it" << endl;
  //cout << newLQ1.Pop() << endl;
  cout << endl;
  
  //Test 5 - Test GetSize and Clear
  cout << "Test 5 - GetSize and Clear Running" << endl;
  //Test GetSize()
  cout << "Outputting the size" << endl;
  cout << newLQ1.GetSize() << endl;
  //Test Clear()
  cout << "Clearing all nodes" << endl;
  newLQ1.Clear();
  cout << endl;
  
  //Test 6 - Test Swap
  cout << "Test 6 - Swap Running" << endl;
  newLQ2.Swap(1); //previously 2
  cout << "Swap 2 - Should display 10->12->11->13->END" << endl;
  newLQ2.Display();
  //Testing to make sure head and tail point at the correct node
  //newLQ2.TestHeadTail();
  cout << "Should display head 10 and tail 13" << endl;
  cout << endl;  

  return 0;
}
*/