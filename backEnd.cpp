// Names: Neely Lovvorn, Audrey Richards
// Course: CS 355-02
// Assignment: Group Project #3
// Due Date: 11/20/23

#include <iostream>
#include <stack>
#include <climits>
#include <fstream>
#include <queue>
using namespace std;

class backEnd
{
private:
      int start;
      int destination;
/* Matrix is a pointer to an array of size numCities. In each index of this array, is another pointer.
 Each of those pointers are pointing to another array of size numCities. These arrays are what will create our numCities-by-numCities matrix
  and store our weight values. These array's indices will act as our destination indices. The array of pointers' indices acts as our start indices. 
  So, if we want the weight value of the path <1 4>, all we have to do is retrieve matrix[1][4]. (See buildMatrix() to see how I built it to be this way) */
      int** matrix;
      int* predecessor;
      int numCities;
      string fileName;
      ifstream file;

public:
      // Neely
      backEnd()
      {
        // Initialize all attributes
        start = -1;
        destination = -1;
        numCities = 0;
        predecessor = nullptr;
        matrix = nullptr;
        fileName = "";
      }

      // Neely
      void setFile(string fn)
      {
        // set the file name
        fileName = fn;
      }
      // Neely
      void buildMatrix()
      {
        file.open(fileName);

        // Get the number of cities, because we want to
          // build a numCities-by-numCities matrix
        file >> numCities;
        
      /* Build matrix to be correct size and all -1's, because when we read the file, we are only reading into the spots that have a path, 
	  and we want a value indicating there is not a path where there isn't */
        matrix = new int*[numCities];
        for (int i = 0; i < numCities; i++)
        {
          matrix[i] = new int[numCities];
          for (int j = 0; j < numCities; j++)
            matrix[i][j] = -1;
        }
        // allocate memorry for predecessor array
        predecessor = new int[numCities];
        
      // read in correct weights from file and place in             
        // correct matrix location
        while(!file.eof())
        {
            file >> start >> destination 
                >> matrix[start][destination];
        }

        file.close();
      }

      // Neely (tester)
      void printMatrix()
      {
        // Print the matrix
        for (int i = 0; i < numCities; i++)
        {
          for (int j = 0; j < numCities; j++)
            cout << matrix[i][j] << " ";
          cout << endl;
        }
        cout << endl;
      }

      // Neely
      void printDegrees()
      {
        // Declair an array to hold the degrees of each city
        int temp[numCities];
        // variable to count degrees
        int d = 0;

        for(int i = 0; i < numCities; i++)
        {
           for(int j = 0; j < numCities; j++)
           {
             // Check if there is an edge
               if(matrix[i][j] != -1)
               {
                 // add one to the degree 
                 d++;
                 temp[i] = d;
               }
           }
          // reset the value of d back to 0 once we increase i
          d = 0;
        }

        // Print out the degrees of each city
        for(int i = 0; i < numCities; i++)
        {
            cout << "Number of cities neighboring city " << i << ": " << temp[i] << endl;
        }
        cout << endl;
      }

      // Neely
      void allConnections()
      {
        // Print every connection in the graph
        // (indicated by a number != -1 in the matrix)
        for(int i = 0; i < numCities; i++)
        {
          for(int j = 0; j < numCities; j++)
          {
            if(matrix[i][j] != -1)
              cout << i << "-->" << j << ", ";
          }
          cout << endl;
        }
      }

      void dijkstra(int start, int destination) 
      {    
         // int array to store the shortest path from the start node
         int distance[numCities];
         // bool array to mark if the node has been visited
         bool visited[numCities];

         // initialize arrays
         for(int i = 0; i < numCities; i++)
         {
             distance[i] = INT_MAX;
             visited[i] = false;
         }

         // set time from start node to 0
         distance[start] = 0;

         // create a queue to store the nodes to be checked
         queue<int> toBeChecked;

         // begin by checking the start position
         toBeChecked.push(start);

        // So we don't have an empty spot at index start
        predecessor[start] = start;

         // iterate until each node has been checked
         while(!toBeChecked.empty())
         {
             // set current to the first node in the queue
             int current = toBeChecked.front();
             // remove the node from the queue
             toBeChecked.pop();
             // mark the node has been visited
             visited[current] = true;
             // iterate through the adjacent nodes of the current node
             for(int adjacent = 0; adjacent < numCities; adjacent++)
             {
                 // if the adjacent node has not been visited and the time to the adjacent node
                 // is greater than the time to the current node plus the edge weight then update 
                 // the distance to the adjacent node
                 if(!visited[adjacent] && matrix[current][adjacent] != -1 && 
                     distance[adjacent] > distance[current] + matrix[current][adjacent])
                 {
                     distance[adjacent] = distance[current] + matrix[current][adjacent];
                     predecessor[adjacent] = current;
                     toBeChecked.push(adjacent);
                 } 
             }
          }
      }
      
      // Audrey
      void shortestRoute(int start, int destination)
      {
          dijkstra(start, destination);
          int current = destination;

          if(current < 0 || current >= numCities)
          {
              cout << "Invalid destination." << endl;
              return;
          }

          stack<int> routeStack;

          while(current != start)
          {
              // Check if the predecessor array is valid
              if (current < 0 || current >= numCities || predecessor == nullptr) 
              {
                  cout << "Invalid predecessor information." << endl;
                  return;
              }

              routeStack.push(current);

              // Update the current node
              current = predecessor[current];
          }     

          routeStack.push(start);
        
          while (!routeStack.empty())
          {
              cout << routeStack.top();
              routeStack.pop();
              if(!routeStack.empty())
                  cout << " --> ";
          }
          cout << endl; 
      }

      // Audrey
      int timeTaken(int start, int destination)
      {
          // int array to store the shortest path time from the start node
          int* time = new int[numCities];
          // bool array to mark if the node has been visited
          bool* visited = new bool[numCities];

          // initialize arrays
          for(int i = 0; i < numCities; i++)
          {
              time[i] = INT_MAX;
              visited[i] = false;
          }

          // set time from start node to 0
          time[start] = 0;

          // create a queue to store the nodes to be checked
          queue<int> toBeChecked;

          // begin by checking the start position
          toBeChecked.push(start);

          // iterate until each node has been checked
          while(!toBeChecked.empty())
          {
              // set current to the first node in the queue
              int current = toBeChecked.front();
              // remove the node from the queue
              toBeChecked.pop();
              // mark the node has been visited
              visited[current] = true;
              // iterate through the adjacent nodes of the current node
              for(int adjacent = 0; adjacent < numCities; adjacent++)
              {
                  // if the adjacent node has not been visited and the time to the adjacent node
                  // is greater than the time to the current node plus the edge weight then update 
                  // the distance to the adjacent node
                  if(!visited[adjacent] && matrix[current][adjacent] != -1 && 
                      time[adjacent] > time[current] + matrix[current][adjacent])
                  {
                      time[adjacent] = time[current] + matrix[current][adjacent];
                      predecessor[adjacent] = current;
                      toBeChecked.push(adjacent);
                  } 
              }
          }
          int travelTime = time[destination];

          delete[] time;
          delete[] visited;
        
          return travelTime;
      }

      // Neely
      ~backEnd()
      {
        // Deallocate the dynamic memory
        for (int i = 0; i < numCities; ++i)
          delete[] matrix[i];
        delete[] matrix;
        delete[] predecessor;
      }
};