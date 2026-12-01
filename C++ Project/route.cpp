// <Your Name>
// <Lab Section Number>
// <Date Submitted>

//------------------------------------------------------
// AUTOGRADER INFO -- IGNORE BUT DO NOT REMOVE
// test_cases: true
// feedback('all')
// 35b24e49-2842-4603-8ba7-0f656200c2d1
//------------------------------------------------------

// Implementation of the Route library helper functions declared in route.h

#include "route.h"

#include <cmath>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

bool isInRange(int row, int col, int numRows, int numCols) {
    // Rows and columns are numbered starting at 1 so 0 and negatives are out of range
    return row >= 1 && row <= numRows && col >= 1 && col <= numCols;
}

void readLocations(ifstream &locationsFile,
                   int &numRows, int &numCols,
                   int &startRow, int &startCol,
                   int &endRow, int &endCol,
                   vector<Planet> &planets) {
    locationsFile >> numRows >> numCols;
    locationsFile >> startRow >> startCol;
    locationsFile >> endRow >> endCol;

    // Every remaining line is one planet: row, column, symbol, ID; keep reading until there is no more data in the file.
    int row = 0;
    int col = 0;
    char symbol = ' ';
    int id = 0;
    while (locationsFile >> row >> col >> symbol >> id) {
        if (isInRange(row, col, numRows, numCols)) {
            Planet newPlanet;
            newPlanet.row = row;
            newPlanet.col = col;
            newPlanet.symbol = symbol;
            newPlanet.id = id;
            newPlanet.name = "";
            newPlanet.visited = false;
            planets.push_back(newPlanet);
        }
        else {
            // Out-of-range planets are reported and left out of the route
            cout << id << " out of range - ignoring" << endl;
        }
    }
}

string cleanName(string name) {
    // Remove every "XX". Searching again from the start after each erase
    size_t position = name.find("XX");
    while (position != string::npos) {
        name.erase(position, 2);
        position = name.find("XX");
    }

    // Replace every underscore with a space
    for (size_t i = 0; i < name.size(); ++i) {
        if (name.at(i) == '_') {
            name.at(i) = ' ';
        }
    }
    return name;
}

void readNames(ifstream &namesFile, vector<Planet> &planets) {
    int id = 0;
    string rawName;

    // Each line is "ID Name", Match each line by ID
    while (namesFile >> id >> rawName) {
        for (int i = 0; i < planets.size(); ++i) {
            if (planets.at(i).id == id) {
                planets.at(i).name = cleanName(rawName);
            }
        }
    }
}

vector<vector<char> > createMap(int numRows, int numCols,
                                int startRow, int startCol,
                                int endRow, int endCol,
                                const vector<Planet> &planets) {
    // Start with grid full of periods
    vector<vector<char> > map(numRows, vector<char>(numCols, '.'));

    // Place each planet's symbol. Turn row/column indices into vector indices
    for (size_t i = 0; i < planets.size(); ++i) {
        map.at(planets.at(i).row - 1).at(planets.at(i).col - 1) =
            planets.at(i).symbol;
    }

    // Mark the starting and ending points
    map.at(startRow - 1).at(startCol - 1) = 'S';
    map.at(endRow - 1).at(endCol - 1) = 'E';

    return map;
}

double distance(int row1, int col1, int row2, int col2) {
    double rowDiff = row1 - row2;
    double colDiff = col1 - col2;
    return sqrt(rowDiff * rowDiff + colDiff * colDiff);
}

int findNearestPlanet(const vector<Planet> &planets,
                      int currentRow, int currentCol) {
    int nearestIndex = -1;
    double nearestDistance = 0.0;

    for (int i = 0; i < planets.size(); ++i) {
        // Only unvisited planets are candidates for the next stop
        if (!planets.at(i).visited) {
            double candidateDistance = distance(currentRow, currentCol,
                                                planets.at(i).row,
                                                planets.at(i).col);

            // Take this planet if it is the first candidate, if it is closer, or if it is the same distance but has a lower ID
            if (nearestIndex == -1 ||
                candidateDistance < nearestDistance ||
                (candidateDistance == nearestDistance &&
                 planets.at(i).id < planets.at(nearestIndex).id)) {
                nearestIndex = i;
                nearestDistance = candidateDistance;
            }
        }
    }
    return nearestIndex;
}

void writeMap(ofstream &outFile, const vector<vector<char> > &map) {
    for (int row = 0; row < map.size(); ++row) {
        for (int col = 0; col < map.at(row).size(); ++col) {
            outFile << map.at(row).at(col);
        }
        outFile << endl;
    }
}

void planAndWriteRoute(ofstream &outFile,
                       vector<Planet> &planets,
                       int startRow, int startCol,
                       int endRow, int endCol) {
    // The route begins at the starting point
    int currentRow = startRow;
    int currentCol = startCol;
    outFile << "Start at " << startRow << " " << startCol << endl;

    // Keep going to the nearest unvisited planet until findNearestPlanet reports that none are left (-1).
    int nextIndex = findNearestPlanet(planets, currentRow, currentCol);
    while (nextIndex != -1) {
        // Mark it visited so it is never chosen again, then move there
        planets.at(nextIndex).visited = true;
        currentRow = planets.at(nextIndex).row;
        currentCol = planets.at(nextIndex).col;

        outFile << "Go to " << planets.at(nextIndex).name << " at "
                << planets.at(nextIndex).row << " "
                << planets.at(nextIndex).col << endl;

        nextIndex = findNearestPlanet(planets, currentRow, currentCol);
    }

    // The route finishes at the ending point. The endl here produces required blank line at the end of the file.
    outFile << "End at " << endRow << " " << endCol << endl;
}
