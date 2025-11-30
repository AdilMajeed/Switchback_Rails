#include "io.h"
#include "simulation_state.h"
#include "grid.h"
#include "trains.h"
#include "switches.h"
#include <fstream>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <filesystem>

extern int currentTick;
extern int trainCount;
extern int switchCount;
extern char switchLetters[];
extern int switchModes[];
extern int switchStates[];
// IO.CPP - Level I/O and logging

using namespace std;

// LOAD LEVEL FILE
// Load a .lvl file into global state.
string trim(const string &s){ // used & to avoid copying the entire string - otherwise would copy entire string, bad for long strings - const so tha func doesnt modify original string
    unsigned long long start = 0;
    unsigned long long end = s.length();

    // Skip leading whitespace
    while (start < end && (s[start] == ' ' || s[start] == '\t' || s[start] == '\r' || s[start] == '\n')){
        start++;
    }
    // Skip trailing whitespace
    while (end > start && (s[end - 1] == ' ' || s[end - 1] == '\t' || s[end - 1] == '\r' || s[end - 1] == '\n')){
        end--;
    }

    return s.substr(start, end - start);  // end - start gives length of trimmed area - trimmed area kay beech kay content ko stored in new str
}

bool isBlankLine(const string &s) {         // checks if a string contains only white / blanck space
    for (int i = 0; i < s.length(); i++) {
        char c = s[i];
        if (c != ' ' && c != '\t' && c != '\r')
            return false;
    }
    return true;
}

bool loadLevelFile(const char *filename){
    // [DEBUG] couts represent error handling - specific functions mein agaar error aye to we know where the problem lies
    if (DEBUG) 
        cout << "[DEBUG] Starting parser...\n";

    // Reset the grid and put hardcoded 100x100 value
    for (int row = 0; row < 100; row++)
        for (int col = 0; col < 100; col++)
            grid[row][col] = ' ';

    trainCount = 0;

    ifstream file(filename);
    if (!file.is_open()){
        cout << "[DEBUG] ERROR: Cannot open level file.\n";
        return false;
    }

    string line;
    string section = "";

    while (getline(file, line)){ // main parsin loop
        line = trim(line);
        if (line == "")
            continue;

        // SECTION HEADERS: detects the headings of of each section and extracts them...
        if (line == "NAME:"){
            if (DEBUG)
                cout << "[DEBUG] Enter NAME\n";
            section = "NAME";
            continue;
        }
        if (line == "ROWS:"){
            if (DEBUG)
                cout << "[DEBUG] Enter ROWS\n";
            section = "ROWS";
            continue;
        }
        if (line == "COLS:"){
            if (DEBUG)
                cout << "[DEBUG] Enter COLS\n";
            section = "COLS";
            continue;
        }
        if (line == "SEED:"){
            if (DEBUG)
                cout << "[DEBUG] Enter SEED\n";
            section = "SEED";
            continue;
        }
        
        if (line == "WEATHER:"){
            if (DEBUG)
                cout << "[DEBUG] Enter WEATHER\n";
            section = "WEATHER";
            continue;
        }

        if (line == "MAP:"){
            if (DEBUG)
                cout << "[DEBUG] Enter MAP\n";
            section = "MAP";

            int skipped = 0;
            int row = 0;

            // skips up to 2 blank lines --- inconsistency in level files thats why
            while (getline(file, line)){
                if (line == "SWITCHES:" || line == "TRAINS:"){
                    section = (line == "SWITCHES:" ? "SWITCHES" : "TRAINS");
                    if (DEBUG)
                        cout << "[DEBUG] MAP END - next section\n";
                    // goto map_done;
                }

                if (skipped < 2 && (line.empty() || isBlankLine(line))){
                    skipped++;
                    if (DEBUG)
                        cout << "[DEBUG] Skipped blank line " << skipped << "/2\n";
                    continue;
                }
                break; // if non-blank line found then stop skipping
            }

            // force exactly 2 blank rows at top -- inconsistency in level files, map has 2 below -- so forces 2 blank rows at the very top in every case
            while (row < 2){
                for (int col = 0; col < COLS; col++)
                    grid[row][col] = ' ';
                
                    if (DEBUG)
                    cout << "[DEBUG] Inserted forced blank row " << row << "\n";
                row++;
            }
 
            do{  // store the first real line and all following
                if (line == "SWITCHES:"){
                    section = "SWITCHES";
                    if (DEBUG)
                        cout << "[DEBUG] MAP END - next section\n";
                    break; // breaks out of loop if its the name of a section
                } 

                if (row >= ROWS)  // prevents writing after / beyond grid lines
                    break;

                // let suppose COL = 60 or anything, adds spaces if line is < 60, else trimms excess part if otherwise - makes sure line = col
                string raw = line;
                while (raw.length() < (unsigned long long)COLS)
                    raw += ' ';
                if (raw.length() > (unsigned long long)COLS)
                    raw = raw.substr(0, COLS);
                // raw mein kitnay cols add karnay hain yay dekh raha hain - agaar ziada hongay to max leyga, otherwise space add kaar deyga
                for (int col = 0; col < COLS; col++)
                    grid[row][col] = raw[col];
                if (DEBUG)
                    cout << "[DEBUG] MAP[" << row << "]: '" << raw << "'\n";
                row++;

            } while (getline(file, line));

            // fills rem rows with spaces ' ' if map ends early - makes sure if map ended early
            while (row < ROWS) {
                for (int col = 0; col < COLS; col++)
                    grid[row][col] = ' ';
                if (DEBUG)
                    cout << "[DEBUG] Padding empty row " << row << " at end of map\n";
                row++;
            }

            continue;
        }

        if (line == "TRAINS:"){
            if (DEBUG)
                cout << "[DEBUG] Enter TRAINS\n";
            section = "TRAINS"; // updates section value to TRAINS after detecting the heading of that particualar section
            continue;
        }

        if (section == "NAME"){ // inp Hard level file - output --- Hardlevelfile
            LEVEL_NAME = trim(line);
            if (DEBUG)
                cout << "[DEBUG] NAME = " << LEVEL_NAME << "\n";
            continue;
        }

        if (section == "ROWS"){
            ROWS = atoi(line.c_str());  // atoi converts string to integer -- will get input of Rows as "25" while reading file - will output 25 as int
            if (DEBUG)
                cout << "[DEBUG] ROWS = " << ROWS << "\n";
            continue;
        }

        // same as rows but for COLS
        if (section == "COLS"){
            COLS = atoi(line.c_str());
            if (DEBUG)
                cout << "[DEBUG] COLS = " << COLS << "\n";
            continue;
        }

        // same as rows but for SEED
        if (section == "SEED"){
            SEED_VALUE = atoi(line.c_str());
            if (DEBUG)
                cout << "[DEBUG] SEED = " << SEED_VALUE << "\n";
            continue;
        }

        // same as name but for WEATHER
        if (section == "WEATHER"){
            WEATHER = trim(line);
            if (DEBUG)
                cout << "[DEBUG] WEATHER = " << WEATHER << "\n";
            continue;
        }

        // ---------- SWITCHES ----------
        if (section == "SWITCHES"){
            if (DEBUG)
                cout << "[DEBUG] Enter SWITCHES\n";

            if (DEBUG)
                cout << "[DEBUG] SWITCH LINE: " << line << "\n";

            string parts[9];
            int index = 0;
            string temp = "";

            for (int i = 0; i < line.length(); i++) { // splits the words spaces ki basis per, reading haar char and stores them in 
                char ch = line[i];
                if (ch == ' '){
                    if (!temp.empty()){
                        parts[index++] = temp;
                        temp.clear();
                    }
                }
                else{
                    temp += ch;
                }
            }

            if (!temp.empty())
                parts[index++] = temp; // if temp stores anything then add it into a new space in parts

            if (index == 9){ // takes the 9 words we just split up (ooper wala block) and uses them to create a swtich
                int i = switchCount++;

                switchLetters[i] = parts[0][0]; // first char of first word as switch letter
                switchModes[i] = (parts[1] == "PER_DIR") ? 0 : 1; // if parts first index containts PER DIR then set val of switchModes to 0 ELSE 1
                // switchModeLabels[i] = ">>" + parts[1] + "<<";
                
                // saves the last block's splitted parts like switch letter, mode etc in switch wali arrays (switches.cpp)
                switchStates[i] = atoi(parts[2].c_str());

                switchThresholdUp[i] = atoi(parts[3].c_str());
                switchThresholdRight[i] = atoi(parts[4].c_str());
                switchThresholdDown[i] = atoi(parts[5].c_str());
                switchThresholdLeft[i] = atoi(parts[6].c_str());

                switchState0Labels[i] = parts[7];
                switchState1Labels[i] = parts[8];

                // to be done...
                switchRows[i] = -1;
                switchColumns[i] = -1;

                if (DEBUG)
                    cout << "[DEBUG] SWITCH ADDED => " << switchLetters[i] << " mode=" << parts[1] << " init=" << switchStates[i] << " K=[" << switchThresholdUp[i] << "," << switchThresholdRight[i] << "," << switchThresholdDown[i] << "," << switchThresholdLeft[i] << "]" << " [" << switchState0Labels[i] << "/" << switchState1Labels[i] << "]\n";
            }

            continue;
        }

        // ---------- TRAINS ----------
        if (section == "TRAINS"){
            if (DEBUG)
                cout << "[DEBUG] TRAIN LINE: " << line << "\n";

            string parts[5]; // hard coded 5 components of train data
            int index = 0;
            string temp;

            // manual split
            for (unsigned long long i = 0; i < line.length(); i++){
                if (line[i] == ' '){
                    if (temp != "" && index < 5){
                        parts[index++] = temp;
                        temp = "";
                    }
                }
                else{
                    temp += line[i];
                }
            } // when space encounter - save current temperory string as a PART / component --- otherwise builds the current part char by char
            
            if (temp != "" && index < 5)
                parts[index++] = temp;

            if (index == 5){ // only works if and only if (discrete biconditional mentioned lol) all 5 component values have been recieved
                int spawn_tick = atoi(parts[0].c_str());
                int col = atoi(parts[1].c_str()); // X
                int row = atoi(parts[2].c_str()); // Y
                int direction = atoi(parts[3].c_str());
                int color = atoi(parts[4].c_str()); 
                // stores in parrallel arrays -- couldve used structs but obv we aint allowed :(
                trainWait[trainCount] = spawn_tick;
                trainRow[trainCount] = row;
                trainCol[trainCount] = col;
                trainDir[trainCount] = direction;
                trainId[trainCount] = color;

                if (DEBUG){ // same debug thing - abdullah has mentioned above, use ctrl f = DEBUG and find above
                    cout << "[DEBUG] TRAIN ADDED -> " << "spawn=" << spawn_tick << " r=" << row << " c=" << col << " dir=" << direction << " color=" << color << "\n";
                }
                trainCount++;
            }
            else{
                if (DEBUG)
                    cout << "[DEBUG] TRAIN LINE ERROR: expected 5 parts\n";
            }
            continue;
        }
    }

    if (DEBUG){
        cout << "\n========== FULL MAP LOADED ==========\n"; // if it shows this then it means 
        for (int r = 0; r < ROWS; r++){
            cout << "|";
            for (int c = 0; c < COLS; c++)
                cout << grid[r][c];
            cout << "|\n";
        }
        cout << "=====================================\n\n";
    }

    for (int row = 0; row < ROWS; row++){
        for (int col = 0; col < COLS; col++){
            
            char ch = grid[row][col]; // only takes / stores letter -- neechay if mein, it continue if encounters non alphabet
            if (!isalpha(ch))
                continue;

            for (int i = 0; i < switchCount; i++){
                if (switchLetters[i] == ch && ch != 'D' && ch != 'S'){ // checks if the extracted letter matches switchLetters array AND D AND S - if yes then stores pos
                    switchRows[i] = row; 
                    switchColumns[i] = col; // sets pos of switch ki row and col
                    if (DEBUG) 
                        cout << "[DEBUG] Switch " << ch << " is at (" << row << "," << col << ")\n";
                }
            }
        }
    }

    if (DEBUG)
        cout << "[DEBUG] PARSING COMPLETE. trainCount = " << trainCount << "\n";

    return true;
}

// INITIALIZE LOG FILES
// Create/clear CSV logs with headers.
void initializeLogFiles(){ // create log files for train simulation to record diff types of data
    filesystem::create_directory("output");

    ofstream f1("output/trace.csv");
    f1 << "Tick,TrainID,X,Y,Direction,State\n";
    f1.close();

    ofstream f2("output/switches.csv");
    f2 << "Tick,Switch,Mode,State\n";
    f2.close();

    ofstream f3("output/signals.csv");
    f3 << "Tick,Switch,Signal\n";
    f3.close();

    ofstream f4("output/metrics.txt");
    f4.close();

    if (DEBUG)
        cout << "[DEBUG] Log files initialized in /output\n";
}


// LOG TRAIN TRACE
// Append tick, train id, position, direction, state to trace.csv.
static const char *dirName[4] = {"UP", "RIGHT", "DOWN", "LEFT"}; //converts direction number (0-3) to human readable text

void logTrainTrace(){
    ofstream f("output/trace.csv", ios::app); // opens file in append mode (ios....)
 
    for (int i = 0; i < trainCount; i++){
        string stateStr;
        // checks what train is doing currently and gives it a status
        if (trainRemoved[i])
            stateStr = "REMOVED";
        else if (trainCrashed[i])
            stateStr = "CRASHED";
        else if (trainWait[i] > 0)
            stateStr = "WAITING";
        else
            stateStr = "MOVING";

        f << currentTick << "," << trainId[i] << "," << trainRow[i] << "," << trainCol[i] << "," << dirName[trainDir[i]] << "," << stateStr << "\n"; // writes the csv file - one line per train
    }
    f.close();
}


// LOG SWITCH STATE
// Append tick, switch id/mode/state to switches.csv.
void logSwitchState(){
    ofstream f("output/switches.csv", ios::app); // does the same as above for switches, opens switches.csv file in append...

    for (int i = 0; i < switchCount; i++){
        f << currentTick << "," << switchLetters[i] << "," << (switchModes[i] == 0 ? "PER_DIR" : "GLOBAL") << "," << switchStates[i] << "\n";
    }
    f.close();
}

// LOG SIGNAL STATE
// Append tick, switch id, signal color to signals.csv.
void logSignalState(){ // does the same for signal
    ofstream f("output/signals.csv", ios::app); // opens signals.csv file in append mode (alishba)

    for (int i = 0; i < switchCount; i++){
        string sig = (switchStates[i] == 0 ? "GREEN" : "RED");
        f << currentTick << "," << switchLetters[i] << "," << sig << "\n";
    }
    f.close();
}

// WRITE FINAL METRICS
// ----------------------------------------------------------------------------
// Write summary metrics to metrics.txt.
void writeMetrics(){
    double avgWaitTime = (trainCount + trainsReached + trainsCrashed > 0) ? (double)totalWaitTime / (trainCount + trainsReached + trainsCrashed) : 0.0;// calcs avg wait time
    double efficiency = (trainCount > 0) ? (100.0 * trainsReached / trainCount) : 0; //calcs efficienct score

    ofstream f("output/metrics.txt");
    // writes metrics to file
    f << "Simulation Metrics\n";
    f << "=================\n";
    f << "Ticks Run: " << currentTick << "\n";
    f << "Trains Delivered: " << trainsReached << "\n";
    f << "Trains Crashed: " << trainsCrashed << "\n";
    f << "Switch Flips: " << totalSwitchFlips << "\n";
    f << "Average Wait Time: " << avgWaitTime << "\n";
    f << "Efficiency Score: " << efficiency << "\n";

    f.close();
}

void printGrid(){ // for debugging purposes
    for (int r = 0; r < ROWS; r++){
        for (int c = 0; c < COLS; c++){
            if (DEBUG)
                cout << grid[r][c];
        }
        if (DEBUG)
            cout << endl;
    }
}


string dirToString(int direction){ // converts direction numbers to human readible strings
    switch(direction)
    {
        case 0: return "UP"; 
        case 1: return "RIGHT";
        case 2: return "DOWN";
        case 3: return "LEFT";
        case -1: return "REMOVED";
    }
    return "?";
}

void printTerminalState(){
    cout << "\nTick: " << currentTick << "\n\n"; // displays current tick counter
    char temp[100][100]; // Temporary grid for overlay

    // Copy grid to temp
    for (int row = 0; row < ROWS; row++)
        for (int col = 0; col < COLS; col++)
            temp[row][col] = grid[row][col];

    // Overlay active trains
    for (int i = 0; i < trainCount; i++){ // prints trains on top using their ID numbers (train 1 becomes "1" and so on...)
        if (!trainRemoved[i]){  // crashed trains remain visible
            temp[trainRow[i]][trainCol[i]] = trainCrashed[i] ? ('0' + trainId[i]) : ('0' + trainId[i]);
        }
    }

    int lastRow = ROWS - 1;
    // for (lastRow; lastRow >= 0; lastRow--){ // find the last non-empty row to avoid printing blank rows 
    //     bool empty = true;
    //     for (int col = 0; col < COLS; col++){ // checks if a specific row is completely empty - detects bottom boundary of map
    //         if (grid[lastRow][col] != ' ') { 
    //             empty = false;  
    //             break; 
    //         }
    //     }
    //     if (!empty) break;
    // }

    for (int row = 0; row <= lastRow; row++){ // replaces all spaces in map with '.' - aik nuqtay say
        for (int col = 0; col < COLS; col++){
            char ch = temp[row][col];
            if (ch == ' ') ch = '.';
            cout << ch;
        }
        cout << "\n";
    }

    cout << "\n";
    for (int i = 0; i < trainCount; i++){ // prints all train states
        string state;

        if (trainRemoved[i]) state = "REMOVED";
        else if (trainCrashed[i]) state = "CRASHED";
        else if (trainWait[i] > 0) state = "WAITING";
        else state = "MOVING";

        cout << "Train " << trainId[i] << " at (" << trainRow[i] << "," << trainCol[i] << ") " << "moving " << dirToString(trainDir[i]) << " [" << state << "]\n";
    }
    cout << "\n"; // keep one line after train details
}