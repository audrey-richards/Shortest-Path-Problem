// Names: Neely Lovvorn, Audrey Richards
// Course: CS 355-02
// Assignment: Group Project #3
// Due Date: 11/20/23

#include <iostream>
#include "backEnd.cpp"
using namespace std;
// Neely
// Front End
int main()
{
  int start = -1;
  int destination = -1;
  int choice = 1;
  string fileName;
  backEnd map;
  
  cout << "Enter the name of the file to used" << endl;
  getline(cin, fileName);
  map.setFile(fileName);
  cout << endl << "Matrix Representation of the Weighted Graph: " << endl;
  map.buildMatrix();
  map.printMatrix();

  cout << endl << "Cities and their number of neighbors: " << endl;
  map.printDegrees();

  cout << endl << "All connections between cities: " << endl;
  map.allConnections();
  cout << endl;
  
  while(choice != -1)
  {
    cout << "Where would you like to start? (0 for " << "Florence, 1 for Muscle Shoals, 2 for Waterloo, 3 " 
	<< endl << "for Saint Florian, 4 for Killen, 5 for " << "Rogersville, 6 for Decatur, and 7 for " << "Huntsville)" << endl;
    cin >> start;
    cin.ignore();
    
    cout << endl;
    cout << "Where would you like your destination to be" << "? (0 for Florence, 1 for Muscle Shoals, 2 for " 
	<< endl << "Waterloo, 3 for Saint Florian, 4 for " << "Killen, 5 for Rogersville, 6 for " << "Decatur, and 7 for Huntsville)" << endl;
    cin >> destination;

    cout << endl;
    
    cout << "Shortest route: " << endl;
    map.shortestRoute(start, destination);

    cout << endl;
  
    cout << "Estimated time with shortest route(in minutes): " << endl;
    cout << map.timeTaken(start, destination);

    cout << endl;
  
    cout << "Would you like to view another route? ( -1 for no, 1 for yes)" << endl;
    cin >> choice;
    cout << endl;
  }

  return 0;
}