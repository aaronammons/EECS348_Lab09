/*
EECS 348 Lab 9 
Matrix Operations
Inputs: Matrix text file
Outputs: Addition, Multiplication, Diagonal sum, 
Row and Col swap, Element updates
------------------------------------------------
Collaboratros: ACM
Author: Aaron Ammons
Date Created: 10/21/25
*/

//AUTHORED BY: Author with help from ACM 
#include <iostream> //cin, cout 
#include <fstream> //read from file
#include <iomanip> //control text spacing 
using namespace std; //to use just cout and cin


//let compiler know these exist 
int** loadMatrix(ifstream& file, int &N);
void printMatrix(int** matrix,int N);
int** addMatrices(int** A, int** B, int N);
int** multiplyMatrices(int** A, int** B, int N);
void sumDiagonals(int** A, int N);
void swapRows(int** A, int N, int row1, int row2);
void swapCols(int** A, int N, int col1, int col2);
void updateMatrix(int** A, int N, int row, int col, int value);
void freeMatrix(int** A, int N);

//AUTHORED BY: Author
int main(){
    string filename; //store name of file to be opened 
    cout << "Enter filename: "; //prompt user for filename
    cin >> filename; //read user unput

    ifstream file(filename); //for file open fail
    if (!file){
        cout << "Unable to open file.\n";
        return 1;
    }

    int N; //hold matrix size 
    file >> N; //read size first
    int** A =loadMatrix(file, N); //load matrix from file 
    int** B =loadMatrix(file, N);
    file.close();

    cout <<"\nMatrix A:\n"; //print original matrix
    printMatrix(A, N);
    cout <<"\nMatrix B:\n"; //print original matrix
    printMatrix(B, N);

    //add matrices 
    cout << "\n1.Add two matrices (A + B):\n";
    int** sum = addMatrices(A, B, N); //add matrix to self
    printMatrix(sum, N); //show result 

    //multiply matrices 
    cout << "\n2.Multiply two matrices (A * A):\n";
    int** product = multiplyMatrices(A, B, N); //multiply by self 
    printMatrix(product, N); //show result 

    //diagonal sum
    cout << "\n3.Sum of diagonals:\n";
    sumDiagonals(A, N);

    //swap rows 
    cout << "\n4.Swap rows 0 and 1:\n";
    swapRows(A, N, 0, 1);
    printMatrix(A, N);

    //swap col
    cout << "\n5.Swap columns 0 and 1:\n";
    swapCols(A, N, 0, 1); //swap first and second rows 
    printMatrix(A, N);

    //update element 
    cout << "\n6.Update element at (1,1) to 99:\n";
    updateMatrix(A, N, 1, 1,99); //swap first and sec col
    printMatrix(A, N);

    //clean
    freeMatrix(A, N);//free orignal matrix mem
    freeMatrix(B, N);//free orignal matrix mem
    freeMatrix(sum, N); //free sum matrix memory
    freeMatrix(product, N); //free product memory 
    cout<< "\nProgram ending.\n";
    return 0;
}

//-------------------------------------------
//function defs
//ALL AUTHORED BY: Author
//-------------------------------------------

//read square matrix from file
int** loadMatrix(ifstream& file, int &N){
    int** matrix = new int*[N];//array of pointers of N size
    for(int i = 0; i < N; i++){ //reading N rows of N nums
        matrix[i] = new int[N];//allocate mem for each row
        for(int j = 0; j < N; j++) {
            file >> matrix[i][j]; //reads nums from file
        }
    }
    return matrix;
}

//display matrices
void printMatrix(int** matrix, int N){
    for(int i = 0; i < N; i++) { //loop through row
        for (int j = 0; j < N; j++) { //loop through col
            cout << setw(4) << matrix[i][j]; //print each element; width = 4
        }
        cout << endl; //move to next line after each row 
    }
}


//add matrices
int** addMatrices(int** A, int** B, int N) {
    int** result = new int*[N]; //create new matrix for result 
    for (int  i = 0; i < N; i++){
        result[i]  = new int[N];//allocate rows
        for (int j = 0;j < N; j++){
            result[i][j] =  A[i][j] + B[i][j]; //add corresponding elements 
        }
    }
    return result; //return matrix result 
}

//multiply matrices
int** multiplyMatrices(int** A, int** B, int N) {
    int** result = new int*[N]; //new matrix for product 
    for (int i = 0; i < N; i++) {
        result[i] = new int[N]; //allocate each row 
        for (int j = 0; j < N; j++){
            result[i][j] = 0; //0 start 
            for(int k = 0; k < N; k++) { //multiply and incr 
                result[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    return result; //product return 
}

//sum diagonal
void sumDiagonals(int** A, int N) {
    int mainDiag = 0; //top left to bottom right diagonal 
    int secDiag = 0; //top right to bottom left diagonal 

    for (int i = 0; i < N; i++){
        mainDiag += A[i][i]; //main diagonal: same row/column index
        secDiag += A[i][N - 1 - i]; //sec diagonal: mirror column
    }

    cout << "Main diagonal sum = " << mainDiag << endl;
    cout << "Secondary diagonal sum = " << secDiag << endl;
}

//swap rows
void swapRows(int** A, int N, int row1, int row2) {
    if (row1 < 0 || row2 < 0 || row1 >= N || row2 >= N) { //check if valid 
        cout << "Invalid row indices.\n";
        return; //stop if invalid 
    }

    for(int j = 0; j < N; j++){ //loop through cols
        int temp = A[row1][j]; //store val temporarily
        A[row1][j] = A[row2][j]; //swap vals
        A[row2][j] = temp;
    }
}

//swap two cols
void swapCols(int** A, int N, int col1, int col2) {
    if (col1 < 0 || col2 < 0 || col1 >= N || col2 >= N) { //check if valid 
        cout << "Invalid column indices.\n";
        return; //sotp if invalid 
    }

    for (int i = 0; i < N; i++){//loop through rows 
        int temp = A[i][col1]; //stroe one val
        A[i][col1] = A[i][col2]; //swap
        A[i][col2] = temp;
    }
}

//update element 
void updateMatrix(int** A, int N, int row, int col, int value) {
    if (row < 0 || col < 0 || row >= N || col >= N) {//check for valid position
        cout << "Invalid indices.\n";
        return;
    }
    A[row][col] = value; //updating matrix element 
}

//free matrix mem
void freeMatrix(int** A, int N) {
    for (int i = 0; i < N; i++) { //free each row
        delete[]A[i];
    }
    delete[]A; //free row pointer array
}