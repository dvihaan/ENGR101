// <Your Name>
// <Lab Section Number>
// <Date Submitted>

//------------------------------------------------------
// AUTOGRADER INFO -- IGNORE BUT DO NOT REMOVE
// test_cases: true
// feedback('all')
// 35b24e49-2842-4603-8ba7-0f656200c2d1
//------------------------------------------------------

/* Header file for the Route library. Contains the Planet struct definition and the prototypes for all
helper functions used by the gLyft route planner (planRoute.cpp). */

#include <fstream>
#include <string>
#include <vector>

using namespace std;

// Holds all of the information about a single planet on the route
struct Planet {
    int row;            // row number on the grid (starts at 1)
    int col;            // column number on the grid (starts at 1)
    char symbol;        // 1-character map symbol (surcharge type)
    int id;             // unique planet ID
    string name;        // corrected planet name
    bool visited;       // true once the driver has gone to this planet
};

// Returns true if (row, col) lies inside a grid with numRows rows and numCols columns
bool isInRange(int row, int col, int numRows, int numCols);

/* Reads the locations file. Stores the grid size, starting point, and ending point in the reference
parameters, and adds every in-range planet to the planets vector. Prints a message for each out-of-range
planet (in the order they appear in the file) */
void readLocations(ifstream &locationsFile,
                   int &numRows, int &numCols,
                   int &startRow, int &startCol,
                   int &endRow, int &endCol,
                   vector<Planet> &planets);

// Fixes data corruption in a planet name
string cleanName(string name);

// Reads the names file and for each planet in the planets vector stores the corrected name
void readNames(ifstream &namesFile, vector<Planet> &planets);

// Builds the map as a vector of vectors of chars
vector<vector<char> > createMap(int numRows, int numCols,
                                          int startRow, int startCol,
                                          int endRow, int endCol,
                                          const vector<Planet> &planets);

// Returns the straight-line distance between (row1, col1) and (row2, col2).
double distance(int row1, int col1, int row2, int col2);

// Returns the index (in planets) of the unvisited planet closest to (currentRow, currentCol)
int findNearestPlanet(const vector<Planet> &planets,
                      int currentRow, int currentCol);

// Writes every row of the map to the output file, one row per line
void writeMap(ofstream &outFile,
              const vector<vector<char> > &map);

// Runs the nearest neighbor algorithm and writes the directions (Start, each "Go to", and End) to the output file
void planAndWriteRoute(ofstream &outFile,
                       vector<Planet> &planets,
                       int startRow, int startCol,
                       int endRow, int endCol);