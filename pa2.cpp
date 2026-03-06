// === Region: Project Declaration ===
//
//  COMP2011 Fall 2024
//  PA2: Simpified MineSweeper Game Using Recursion
//
//  Your name: SU, Ziwen
//  Your ITSC email:           zsuat@connect.ust.hk
//
//  Note: Generative AI is NOT allowed in completing your lab exercises or programming assignments
//  Reference: https://course.cse.ust.hk/comp2011/web/code.html
//
//  Declaration:
//  I declare that I am not involved in plagiarism
//  I understand that both parties (i.e., students providing the codes and students copying the codes) will receive 0 marks.
//
//  Project TA:  BAI, Sikai (sbaiae@connect.ust.hk)
//
//  For code-level questions, please send a direct email to the above TA.
//  Asking questions with code blocks in a public discussion forum (e.g., Piazza) may cause plagiarism issues
//  Usually, you will get the quickest response via a direct email.
//
//  Possible usage of the program:
//
//  Method 1: You can display the output on the terminal
//
//  Mac/Linux: ./pa2 < testcase/inputX.txt
//  Windows  :  Get-Content testcase/inputX.txt | ./pa2
//
//  Method 2: You can redirect the output to a text file, and then open the text file for checking
//
//  Mac/Linux: ./pa2 < testcase/inputX.txt > myOutputX.txt
//  Winodws  :  Get-Content testcase/inputX.txt | ./pa2 > myOutputX.txt
//
// =====================================
#include <iostream>
#include <fstream>
using namespace std;

const int MAX_ROWS = 20;
const int MAX_COLS = 30;

const char CELL_EMPTY = '.';
const char CELL_MINE = '*';
const char CELL_EMPTY_EXPLORED = ' ';

enum GameOptionType
{
    GAME_OPTION_EXIT = 0,    // 0
    GAME_OPTION_LOAD_INPUT,  // 1
    GAME_OPTION_MAKE_MOVE,   // 2
    MAX_GAME_OPTION          // 3  only use in the displayGameoptionmenu
};
const char *GAME_OPITION_TEXT[] = {
    "Exit the Game",
    "Load mine map",
    "Make a move"};


bool isValidRowCol(int row, int col, int numRows, int numCols)
{
    return (row >= 0) && (row < numRows) && (col >= 0) && (col < numCols); // one of them is false, will cause this to return false;
}


void displayGameOptionMenu()
{
    int maxGameOption = int(MAX_GAME_OPTION);  // =3;
    cout << "== Game Menu ==" << endl;
    for (int i = 0; i < maxGameOption; i++)
    {
        cout << i << ": " << GAME_OPITION_TEXT[i] << endl;
    }
}

// === Start the recursion coding tasks for PA2 ===

// TODO: Implement fillMapUsingRecursion
// This function fills in a 2D array with the input character in a given range using recursion
// Note: You MUST USE recursion to implement this function
// 0 marks will be given if you use loops to implement this function 
//
// @param map: The 2D array storing the map information
// @param startRow: The start row index
// @param startCol: The start column index
// @param endRow: The end row index
// @param endCol: The end column index
// @param initChar: The character to fill the 2D array
void fillMapUsingRecursion(char map[MAX_ROWS][MAX_COLS], int startRow, int startCol, int endRow, int endCol, char initChar)
{
     // ending condition, if it is the last Row, then the recursion stops
    if (startRow > endRow && startCol > endCol){ 
        return; //use return to end the recursion
    }
    // ending of the col condition, move to the next row, with 0 as initial value of the first col 
    if (startCol > endCol){ 
        fillMapUsingRecursion(map, startRow+1 , 0, endRow, endCol, initChar);
    }
    // it will print the initChar.
    // debug this 
    else if (startCol <= endCol){ 
        map[startRow][startCol] = initChar;
        fillMapUsingRecursion(map, startRow , startCol+1, endRow, endCol, initChar);
    }

}


// TODO: Implement countCharFromMapUsingRecursion
// This function counts the number of characters in a 2D array in a given range using recursion
// Note: You MUST USE recursion to implement this function
// 0 marks will be given if you use loops to implement this function 
//
// @param map: The 2D array storing the map information
// @param startRow: The start row index
// @param startCol: The start column index
// @param endRow: The end row index
// @param endCol: The end column index
// @param ch: The character to be counted from the 2D array

int countCharFromMapUsingRecursion(const char map[MAX_ROWS][MAX_COLS],int startRow, int startCol, int endRow, int endCol, char ch)
{
   
    // ending condition
    if (startRow > endRow ){
        return 0;
    }
    // end of the line.
    if (startCol > endCol){
        return countCharFromMapUsingRecursion(map,startRow+1, 0, endRow,endCol,ch);
    }
    else {
        if (map[startRow][startCol] == ch){
        
            return 1 + countCharFromMapUsingRecursion(map,startRow, startCol + 1, endRow,endCol,ch);
        }
       else {
         return 0 + countCharFromMapUsingRecursion(map,startRow, startCol + 1, endRow,endCol,ch);
       }
        return countCharFromMapUsingRecursion(map,startRow, startCol + 1, endRow,endCol,ch);
    }
    //return 0; // delete this line to get started
}

// TODO: Implement exploreMapUsingRecursion
// This function explores (i.e., updates) the current map 
// Note: You MUST USE recursion to implement this function
// 0 marks will be given if you use loops to implement this function 
//
// @param realMap: The 2D array storing the real map information
// @param currentMap: The 2D array storing the current map (i.e., the exploring map) information
// @param numRows: The number of rows for the maps (both maps have the same size)
// @param numCols: The number of columns for the maps (both maps have the same size)
// @param row: The row index to explore
// @param col: The col index to explore
// we use a helper function to count the number of mines of the surrounding
int count_mines_surrounded(const char realMap[MAX_ROWS][MAX_COLS], int numRows, int numCols, int row, int col)
{
    int count = 0;

    // Check all 8 surrounding cells
    if (row > 0 && col > 0 && realMap[row - 1][col - 1] == CELL_MINE){
        count ++;
        }
    if (row > 0 && realMap[row - 1][col] == CELL_MINE){
        count ++;
    }
    if (row > 0 && col < numCols - 1 && realMap[row - 1][col + 1] == CELL_MINE){
        count ++;
    }
    if (col > 0 && realMap[row][col - 1] == CELL_MINE){
        count ++;
    }
    if (col < numCols - 1 && realMap[row][col + 1] == CELL_MINE){
        count ++;
    }
    if (row < numRows - 1 && col > 0 && realMap[row + 1][col - 1] == CELL_MINE){
        count ++;
    }
    if (row < numRows - 1 && realMap[row + 1][col] == CELL_MINE){
        count ++;
    }
    if (row < numRows - 1 && col < numCols - 1 && realMap[row + 1][col + 1] == CELL_MINE){
        count ++;
    }

    return count;
}
void exploreMapUsingRecursion(const char realMap[MAX_ROWS][MAX_COLS], char currentMap[MAX_ROWS][MAX_COLS],
                              int numRows, int numCols, int row, int col)
{
    // row & col ; entered by users.
    // we are going to make a function that if the user entered a position, which is sure to be empty and not explored yet.
    if (row < 0 || row >= numRows || col < 0 || col >= numCols || currentMap[row][col] == CELL_EMPTY_EXPLORED) {
        return;
    }

    // first we check whether the cell is empty or not. if it is then run this
    if (realMap[row][col] == CELL_EMPTY) {
        // if it is empty then we set it to be explored.
        // currentMap[row][col] = CELL_EMPTY_EXPLORED;

        // and then we need to count and move to the next block, first if there is no mine in the 8 blocks, then we explore it, and then 
        int mines_srrounded = count_mines_surrounded(realMap, numRows, numCols, row, col);
        if (mines_srrounded == 0) {
            currentMap[row][col] = CELL_EMPTY_EXPLORED;
            if (row > 0 && col > 0 && realMap[row - 1][col - 1] == CELL_EMPTY) {
                exploreMapUsingRecursion(realMap, currentMap, numRows, numCols, row - 1, col - 1);
            }
            if (row > 0 && realMap[row - 1][col] == CELL_EMPTY) {
                exploreMapUsingRecursion(realMap, currentMap, numRows, numCols, row - 1, col);
            }
            if (row > 0 && col < numCols - 1 && realMap[row - 1][col + 1] == CELL_EMPTY) {
                exploreMapUsingRecursion(realMap, currentMap, numRows, numCols, row - 1, col + 1);
            }
            if (col > 0 && realMap[row][col - 1] == CELL_EMPTY) {
                exploreMapUsingRecursion(realMap, currentMap, numRows, numCols, row, col - 1);
            }
            if (col < numCols - 1 && realMap[row][col + 1] == CELL_EMPTY) {
                exploreMapUsingRecursion(realMap, currentMap, numRows, numCols, row, col + 1);
            }
            if (row < numRows - 1 && col > 0 && realMap[row + 1][col - 1] == CELL_EMPTY) {
                exploreMapUsingRecursion(realMap, currentMap, numRows, numCols, row + 1, col - 1);
            }
            if (row < numRows - 1 && realMap[row + 1][col] == CELL_EMPTY) {
                exploreMapUsingRecursion(realMap, currentMap, numRows, numCols, row + 1, col);
            }
            if (row < numRows - 1 && col < numCols - 1 && realMap[row + 1][col + 1] == CELL_EMPTY) {
                exploreMapUsingRecursion(realMap, currentMap, numRows, numCols, row + 1, col + 1);
            }
        }
        else {
            currentMap[row][col] = mines_srrounded + '0';
        }
    }
    
}

// === End the recursion coding tasks for PA2 === 



void displayMap(char map[MAX_ROWS][MAX_COLS], int numRows, int numCols)
{
    int r, c;

    // display column numbers
    cout << "  ";
    for (c = 0; c < numCols; c++)
        cout << c % 10 << " ";
    cout << endl;

    // display map and row numbers (on the left)
    for (r = 0; r < numRows; r++)
    {
        cout << r % 10 << " ";
        for (c = 0; c < numCols; c++)
            cout << map[r][c] << " ";
        cout << endl;
    }
}
//  we will runt this function twice and then the first time will print the first one.this function is going to print this
 /*
 The real map: 
    0 1 2 3 4 5 6 7 8
0 . . * . . * * . .
1 . . . . . . * . .
2 . . . . . . . * .
3 . . . . . . * * .
4 . . . . . . . . .
5 * . . . . . . . .
6 . . . . . . . . .
7 . . . . . . . . * 
8 . * . . . . . . .
The current map:
    0 1 2 3 4 5 6 7 8
0 . . . . . . . . .
1 . . . . . . . . .
2 . . . . . . . . .
3 . . . . . . . . .
4 . . . . . . . . .
5 . . . . . . . . .
6 . . . . . . . . .
7 . . . . . . . . .
8 . . . . . . . . .
*/

void handleLoadMap(char realMap[MAX_ROWS][MAX_COLS], char currentMap[MAX_ROWS][MAX_COLS],
                   int &numRows, int &numCols)
{

    char filename[100];
    int r, c;

    cout << "Enter the map file name: ";
    cin >> filename;
    fstream fin(filename);
    fin >> numRows >> numCols;

    // Fill both the realMap and currentMap as CELL_EMPTY
    fillMapUsingRecursion(realMap, 0, 0, numRows - 1, numCols - 1, CELL_EMPTY);
    fillMapUsingRecursion(currentMap, 0, 0, numRows - 1, numCols - 1, CELL_EMPTY);

    fin.ignore(); // ignore and move to the next line, start to read the map characters

    for (r = 0; r < numRows; r++)
    {
        for (c = 0; c < numCols; c++)
        {
            fin >> realMap[r][c];
        }
    }
    fin.close();
}

bool handleMakeMove(char realMap[MAX_ROWS][MAX_COLS], char currentMap[MAX_ROWS][MAX_COLS],int numRows, int numCols)
{
    int row, col; // define row and col;

    // the user will input 2 to activate this function in case 2, and then they will enter two values, the row and the col
    // and then we should use the row and col to do further calculation and justification.


    cout << "Enter your move (row column): ";
    cin >> row >> col; 

    // the probabilities.
    // only realmap contains the mine, so we are checking whether the given coordinate contain a mine or not in the realMap;
    // the currentMap wont end the game, it will only return false to the gameFinish if the position is empty.

    if (!isValidRowCol(row, col, numRows, numCols))  // when the input values exceeds the boundaries. then we return false.
    {
        cout << "Error: Invalid row/column: " << row << " " << col << endl;
        return false;                       // game continues
    }

    if (realMap[row][col] == CELL_MINE)  // when the position contains a mine, then return true.
    {
        cout << "Game over: hit a mine at row/column: " << row << " " << col << endl;
        return true;                      // game finsihed
    }

    if (currentMap[row][col] != CELL_EMPTY) // the position is not empty.it has been explored.
    {
        cout << "Error: The cell row/column is explored: " << row << " " << col << endl;
        return false;                         // game continues
    }
    

    exploreMapUsingRecursion(realMap, currentMap, numRows, numCols, row, col);
    cout << "Success: Explore the current map at row/column: " << row << " " << col << endl;
    cout << "The current map: " << endl;
    displayMap(currentMap, numRows, numCols);
    return false;
}

bool checkGameWin(char realMap[MAX_ROWS][MAX_COLS], char currentMap[MAX_ROWS][MAX_COLS],
                  int numRows, int numCols)
{
    // count the number of mines from the real map
    int countMines = countCharFromMapUsingRecursion(realMap, 0, 0, numRows-1, numCols-1, CELL_MINE);

    // count the number of empty cells in the current map
    int countEmpty = countCharFromMapUsingRecursion(currentMap, 0, 0, numRows-1, numCols-1, CELL_EMPTY);

    cout << "The total number of mines in the real map is: " << countMines << endl;
    cout << "The total number of empty cells in the current map is: " << countEmpty << endl;

    // End the game if both numbers are equal
    return countMines == countEmpty;
}

int main() 
{

    int inputOption;
    GameOptionType gameOption;
    bool gameFinish = false;
    char realMap[MAX_ROWS][MAX_COLS];
    char currentMap[MAX_ROWS][MAX_COLS];
    int numRows, numCols;
    numRows = numCols = 0;

    while (!gameFinish) /// gameFinish = false /// !gameFinish = true
    {
        displayGameOptionMenu(); // this function will print the informatin of the game menu, using the input value of int maxGameOption = 3
        cout << "Enter your option: ";
        cin >> inputOption;    //since inputOPtion is integer type so the input value is  0,1,2,3
        gameOption = GameOptionType(inputOption);
        switch (gameOption)
        {
        case GAME_OPTION_EXIT:  // case : 0 
            gameFinish = true;
            break;
        case GAME_OPTION_LOAD_INPUT: // case : 1
            handleLoadMap(realMap, currentMap, numRows, numCols);      
            cout << "The real map: " << endl;
            displayMap(realMap, numRows, numCols);      // initialization : draw the map 
            cout << "The current map: " << endl;
            displayMap(currentMap, numRows, numCols);   // initialization : draw the map 
            break;
        case GAME_OPTION_MAKE_MOVE:    // case : 2
            gameFinish = handleMakeMove(realMap, currentMap, numRows, numCols); // check whether the game is finsihed or not.// if true, finished
            if (!gameFinish) 
            {
                if (checkGameWin(realMap, currentMap, numRows, numCols))
                {
                    cout << "Game finished! All non-mine cells are explored!" << endl;
                    gameFinish = true;
                }
            }
            break;
        default:
            cout << "Unsupported option: " << inputOption << endl; // if the inputOPtion is not matched, then print this msg
        }
    }

    return 0;
}