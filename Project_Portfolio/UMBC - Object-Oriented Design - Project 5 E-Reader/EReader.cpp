//Title: Book.cpp
//Author: Jeremy Dixon
//Term: Spring 2019
//Description: This is the CPP file for the object class EReader
#include "EReader.h"


//Name: EReader - Default Constructor
//Precondition: None
//Postcondition: Creates a new EReader
EReader::EReader(){ cout << "Welcome to the UMBC E-Reader" << endl; }


//Name: EReader - Overloaded Constructor
//Precondition: None
//Postcondition: Creates a new EReader and passes the book filename
EReader::EReader(string filename){ LoadCatalog(filename);}


//Name: ~EReader - Destructor
//Precondition: Requires EReader
//Postcondition: Each memory address in EReader is deallocated
EReader::~EReader(){
  
  // delete each book in m_bookCatalog
  for(unsigned int i = 0; i < m_bookCatalog.size(); i++){

    delete m_bookCatalog.at(i);
    m_bookCatalog.at(i) = nullptr;

  }
  
}

//Name: LoadCatalog(string filename)
//Precondition: Requires filename
//Postcondition: Loads the file into the m_bookCatalog (as books)
void EReader::LoadCatalog(string filename){
  
  fstream bookStream(filename);
  
  if(bookStream.is_open()){
    string title, author;
    int rank;
    double price;
    
    // while there is a new item to assign to title
    while(getline(bookStream, title, ',')){
      
      getline(bookStream, author, ',');
      
      bookStream >> rank;

      // manual delimitation of ',' to help >>
      if(bookStream.peek() == ',')
	      bookStream.ignore();
      
      bookStream >> price;

      // manual delimitation of bookStream endline
      if(bookStream.peek() == ',')
        bookStream.ignore();      
      if(bookStream.peek() == '\n')
        bookStream.ignore();
      
      // assign line items to next element in m_bookCatalog
      Book* newBook = new Book(title, author, rank, price);
      m_bookCatalog.push_back(newBook);
    }
    
    bookStream.close();
    cout << "Catalog populated with " << m_bookCatalog.size() << " books" << endl;

  }
  else
    cout << endl << "\tBook file not found. Program may function unexpectedly" << endl;

}


//Name: MainMenu
//Precondition: None
//Postcondition: Manages the application and the menu
void EReader::MainMenu(){
  
  int choice;
  
  do{
    cout << endl << "What would you like to do?" << endl
      << "1) Display all Books" << endl
      << "2) Add Book to Readlist" << endl
      << "3) Display Readlist" << endl
      << "4) Sort Readlist by Price" << endl
      << "5) Quit" << endl
      // custom option added by student for additional functionality
      << "***** Additional Options *****" << endl
      << "6) Read" << endl;
    
    cin >> choice;
    
    switch(choice)
      {
      case 1:
        DisplayBooks();
        break;
	
      case 2:
        AddBook();
        break;
	
      case 3:
        DisplayReadlist();
        break;
	
      case 4:
        SortReadlist();
        break;

      case 6:
        Read();
        break;
	
      default: // invalid input simply re-displays main menu
	      break;
    }
    
  } while(choice != 5);
  
  cout << endl << "\tThank you for using the UMBC E-Reader" << endl << endl;

}


//Name: DisplayBooks
//Precondition: Displays all 150 books
//Postcondition: Lists all books (numbered)
void EReader::DisplayBooks(){

  cout << endl << "***** Book Catalog *****" << endl;

  for(unsigned int i = 0; i < m_bookCatalog.size(); i++){

    cout << setw(3) << right << i + 1 << ")";
    cout << *m_bookCatalog.at(i) << endl;

  }
  
}


//Name: AddBook
//Precondition: m_bookCatalog is populated
//Postcondition: Displays the current list and adds a book
//               to the m_readList
void EReader::AddBook(){
  
  unsigned int bookIndex = -1; // arbitrary invalid value initialization
  
  cout << "Choose the book you would like to add to your reading list" << endl;
  DisplayBooks();
  cout << endl;
  
  // validate user input
  while(bookIndex < 0 || bookIndex > m_bookCatalog.size()){
    cout << "Enter the index of the book you would like to add (0 to return to menu): ";
    cin >> bookIndex;
  }

  if(bookIndex == 0)
    return;
  
  else{
    Book* chosenBook = m_bookCatalog.at(bookIndex - 1);
    bool lowerPrice = false; // true if chosenBook is cheaper than
                             // the first book in m_readList
    
    if(not m_readList.IsEmpty())
      // return whether chosenBook is less expensive than the first book
      // in m_readList
      lowerPrice = *chosenBook < m_readList.Front();
    
    // adds chosenBook to front of m_readList if it is more expensive than
    // m_head, otherwise adds to end of m_readList
    m_readList.Push(*chosenBook, lowerPrice);

    cout << chosenBook -> getTitle() << " by " << chosenBook -> getAuthor()
	    << " was added to your Readlist" << endl;
  }

}


//Name: DisplayReadlist
//Precondition: None (can be empty)
//Postcondition: Displays the readlist
void EReader::DisplayReadlist(){
  
  if(m_readList.IsEmpty())
    cout << endl << "Readlist is empty" << endl;
  
  else // displays indexed contents of m_readList
    cout << endl << "***** Readlist *****" << endl << m_readList;

}


//Name: SortReadlist()
//Precondition: Requires Readlist
//Postcondition: Uses the overloaded < operator in Book to sort
//               the prices from high to low in the m_readList
void EReader::SortReadlist(){

  if(m_readList.IsEmpty())
    cout << endl << "Readlist is empty" << endl;

  else{
    int i = 1;
    
    // indexes through m_readList, swapping nodes if previous book
    // cost less than the current book
    while(i++ < m_readList.GetSize() - 1){
      
      if(m_readList[i-1] < m_readList[i]){

        m_readList.Swap(i);
        i = 1; // no efficiency concerns [O(n^2)] in resetting
               // traversal on swap

      }
      
    }
    
    // checks edge case between first two nodes
    // normally, Push() would remove the need to do this
    // by always pushing the most expensive book to the top of the list
    if(m_readList[0] < m_readList[1])
      m_readList.Swap(1);
    
    cout << endl << "Readlist sorted successfully" << endl;
  }
}


//Name: Read()
//Precondition: Requires Readlist
//Postcondition: Displays details of first book in the m_readList
//               and removes it from the m_readList
// custom function by student to add functionality to the project
void EReader::Read(){

  if(m_readList.IsEmpty())
    cout << endl << "Readlist is empty" << endl;

  else{
    // pops the next queued node in m_readList
    Book readMe = m_readList.Pop();
    
    cout << endl << "You read " << readMe.getTitle()
      << " by " << readMe.getAuthor() << endl;
  }

}