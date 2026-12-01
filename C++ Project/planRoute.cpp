// <Your Name>
// <Lab Section Number>
// <Date Submitted>

//------------------------------------------------------
// AUTOGRADER INFO -- IGNORE BUT DO NOT REMOVE
// test_cases: true
// feedback('all')
// 35b24e49-2842-4603-8ba7-0f656200c2d1
//------------------------------------------------------

/* Driver program for the gLyft route planner. Reads the locations and names files, plans a route with
the nearest neighbor algorithm, and writes the map and directions to journey.txt. */

#include "route.h"

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    // Get both filenames from the user.
    string locationsFilename;
    string namesFilename;
    cout << "Enter Locations Filename: ";
    cin >> locationsFilename;
    cout << "Enter Names Filename: ";
    cin >> namesFilename;

    // Open both files; exit gracefully if either one fails.
    ifstream locationsFile(locationsFilename);
    ifstream namesFile(namesFilename);
    if (!locationsFile.is_open() || !namesFile.is_open()) {
        cout << "Input file could not be opened" << endl;
        return 1;
    }

    // Read the driver info and the in-range planets.
    int numRows = 0;
    int numCols = 0;
    int startRow = 0;
    int startCol = 0;
    int endRow = 0;
    int endCol = 0;
    vector<Planet> planets;
    readLocations(locationsFile, numRows, numCols, startRow, startCol,
                  endRow, endCol, planets);

    // Look up and correct the name of each planet.
    readNames(namesFile, planets);

    locationsFile.close();
    namesFile.close();

    // Build the map of the driver's range.
    vector<vector<char> > map = createMap(numRows, numCols,
                                          startRow, startCol,
                                          endRow, endCol, planets);

    // Write the map followed by the planned route to journey.txt.
    ofstream journeyFile("journey.txt");
    writeMap(journeyFile, map);
    planAndWriteRoute(journeyFile, planets, startRow, startCol,
                      endRow, endCol);
    journeyFile.close();

    return 0;
}
