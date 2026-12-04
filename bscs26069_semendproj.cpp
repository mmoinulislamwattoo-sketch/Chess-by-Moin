#include<iostream>
#include<string>
#include<cctype>
#include<cstdlib>
using namespace std;
const int SIZE = 8;
char board[SIZE][SIZE];
struct Move{
    int fromRow;
    int fromCol;
    int toRow;
    int toCol;
    bool valid;
};
void initializeBoard();
void displayBoard();
void clearBoard();
bool isInsideBoard(int row, int col);
bool isEmptySquare(int row, int col);
string getPlayerInput();
bool isValidCoordinate(char file, char rank);
void switchTurn();
char currentPlayer = 'W';
void displayCurrentPlayer();
Move parseMove(string input);
bool isPlayerPiece(int row, int col);
bool isOpponentPiece(int row, int col);
bool isValidMove(Move move);
bool isValidPawnMove(Move move);
bool isValidKnightMove(Move move);
bool isPathClear(Move move);
bool isValidRookMove(Move move);
bool isValidBishopMove(Move move);
bool isValidQueenMove(Move move);
bool isValidKingMove(Move move);
bool belongsToPlayer(char piece, char player);
int main(){
    initializeBoard();
    displayBoard();
    getPlayerInput();
    return 0;
}
void clearBoard(){
    for(int i = 0; i < SIZE; i++){
        for(int j = 0; j < SIZE; j++){
            board[i][j] = ' ';
        }
    }
}
void initializeBoard(){
    clearBoard();
    board[0][0] = 'r';
    board[0][1] = 'n';
    board[0][2] = 'b';
    board[0][3] = 'q';
    board[0][4] = 'k';
    board[0][5] = 'b';
    board[0][6] = 'n';
    board[0][7] = 'r';

    for(int col = 0; col < SIZE; col++)
    {
        board[1][col] = 'p';
    }
    for(int col = 0; col < SIZE; col++)
    {
        board[6][col] = 'P';
    }
    board[7][0] = 'R';
    board[7][1] = 'N';
    board[7][2] = 'B';
    board[7][3] = 'Q';
    board[7][4] = 'K';
    board[7][5] = 'B';
    board[7][6] = 'N';
    board[7][7] = 'R';
}
void displayBoard(){
    cout<<"     a    b    c    d    e    f    g    h"<<endl;
    cout<<"-------------------------------------------------"<<endl;
    for(int i = 0; i < SIZE; i++){
        cout<< 8 - i <<" | ";
        for(int j = 0; j < SIZE; j++){
            cout<<" "<<board[i][j]<<" | ";
        }
        cout<<endl;
        cout<<"---------------------------------------------"<<endl;
    }
}
bool isInsideBoard(int row, int col){
    if(row >= 0 && row < SIZE && col >= 0 && col < SIZE){
        return true;
    }else{
        return false;
    }
}
bool isEmptySquare(int row, int col){
    if(!isInsideBoard(row, col)){
        return false;
    }
    if(board[row][col] == ' '){
        return true;
    }else{
        return false;
    }
}
string getPlayerInput(){
    string move;
    cout<<"Enter a move: "<<endl;
    getline(cin, move);
    return move;
}
void switchTurn(){
    
    if(currentPlayer == 'W'){
        currentPlayer = 'B';
    }else{
        currentPlayer = 'W';
    }
}
void displayCurrentPlayer(){
    if(currentPlayer =='W'){
        cout<<"Its White's turn!"<<endl;
    }else{
        cout<<"Its Black's turn!"<<endl;
    }
}
bool isValidCoordinate(char file, char rank){
    if(file >= 'a'&& file <= 'h'&& rank >= '1' && rank <= '8'){
        return true;
    }else{
        return false;
    }
}
Move parseMove(string input){
    Move move;
    move.valid = false;
    if(input.length() != 5 || input[2] != ' '){
        return move;
    }
    char fromFile = input[0];
    char fromRank = input[1];
    char toFile = input[3];
    char toRank = input[4];
    if(!isValidCoordinate(fromFile, fromRank) || !isValidCoordinate(toFile, toRank)){
        return move;
    }
    move.fromCol = fromFile - 'a';
    move.fromRow = '8' - fromRank;
    move.toCol = toFile - 'a';
    move.toRow = '8' - toRank;
    move.valid = true;
}
bool isPlayerPiece(int row, int col){
    if(!isInsideBoard(row,col)){
        return false;
    }
    if(currentPlayer == 'W' && isupper(board[row][col])){
        return true;
    }
    if(currentPlayer == 'B' && islower(board[row][col])){
        return true;
    }
    return false;
}
bool isOpponentPiece(int row, int col){
    if(!isInsideBoard(row,col)){
        return false;
    }
    if(isEmptySquare(row, col)){
        return false;
    }
    if(currentPlayer == 'W' && islower(board[row][col])){
        return true;
    }
    if(currentPlayer == 'B' && isupper(board[row][col])){
        return true;
    }
    return false;
}
bool isValidMove(Move move){
    if(!move.valid){
        return false;
    }
    if(!isPlayerPiece(move.fromRow, move.fromCol)){
        return false;
    }
    if(isPlayerPiece(move.toRow, move.toCol)){
        return false;
    }
    return true;
}
bool isValidPawnMove(Move move){
    if(!isValidMove(move)){
        return false;
    }
    int fromRow = move.fromRow;
    int fromCol = move.fromCol;
    int toRow = move.toRow;
    int toCol = move.toCol;
    int direction;
    if(currentPlayer == 'W'){
        direction = -1;
    }else{
        direction = 1;
    }
    if(toCol == fromCol && toRow == fromRow + direction && isEmptySquare(toRow, toCol)){
        return true;
    }
    int startingRow;
    if(currentPlayer == 'W'){
        startingRow = 6;
    }else{
        startingRow = 1;
    }    
    if(fromRow == startingRow && toCol == fromCol && toRow == fromRow + (2 * direction) && isEmptySquare(fromRow + direction, fromCol) && isEmptySquare(toRow, toCol)){
        return true;
    }
    if(toRow ==fromRow + direction && (toCol == fromCol + 1 || toCol == fromCol - 1) && isOpponentPiece(toRow, toCol)){
        return true;
    }
    return false;
}
bool isValidKnightMove(Move move){
    if(!isValidMove(move)){
        return false;
    }
    int fromRow = move.fromRow;
    int fromCol = move.fromCol;
    int toRow = move.toRow;
    int toCol = move.toCol;
    int rowDifference = abs(toRow - fromRow);
    int colDifference = abs(toCol - fromCol);
    if((rowDifference == 2 && colDifference == 1) || (rowDifference == 1 && colDifference == 2)){
        return true;
    }
    return false;
}
bool isPathClear(Move move){
    int fromRow = move.fromRow;
    int fromCol = move.fromCol;
    int toRow = move.toRow;
    int toCol = move.toCol;
    int rowStep = 0;
    int colStep = 0;
    if(toRow > fromRow){
        rowStep = 1;
    }else if(toRow < fromRow){
        rowStep = -1;
    }
    if(toCol > fromCol){
        colStep = 1;
    }else if(toCol < fromCol){
        colStep = -1;
    }
    int currentRow = fromRow + rowStep;
    int currentCol = fromCol + colStep;
    while(currentRow != toRow || currentCol != toCol){
        if(!isEmptySquare(currentRow, currentCol)){
            return false;
        }
        currentRow += rowStep;
        currentCol += colStep;
    }
    return true;
}
bool isValidRookMove(Move move){
    if(!isValidMove(move)){
    return false;
    }
    int fromRow = move.fromRow;
    int fromCol = move.fromCol;
    int toRow = move.toRow;
    int toCol = move.toCol;
    if(fromRow == toRow || fromCol == toCol){
        if(isPathClear(move)){
            return true;
        }
    }
    return false;
}
bool isValidBishopMove(Move move){
    if(!isValidMove(move)){
        return false;
    }
    int rowDifference = abs(move.toRow - move.fromRow);
    int colDifference = abs(move.toCol - move.fromCol);
    if(rowDifference == colDifference && isPathClear(move)){
        return true;
    }
    return false;
}
bool isValidQueenMove(Move move){
    if(!isValidMove(move)){
        return false;
    }
    if(isValidRookMove(move) || isValidBishopMove(move)){
        return true;
    }
    return false;
}
bool isValidKingMove(Move move)
{
    if(!isValidMove(move))
    {
        return false;
    }

    int rowDifference = abs(move.toRow - move.fromRow);
    int colDifference = abs(move.toCol - move.fromCol);

    if(rowDifference <= 1 && colDifference <= 1)
    {
        return true;
    }

    return false;
}
bool belongsToPlayer(char piece, char player)
{
    if(player == 'W' && isupper(piece))
    {
        return true;
    }

    if(player == 'B' && islower(piece))
    {
        return true;
    }

    return false;
}