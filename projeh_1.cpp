#include <iostream>
#include <vector> 
#include <cstdlib>
#include <ctime> 
#include <windows.h>
using namespace std;
bool gamerunnig = true;
const int Size = 4;
int SCORE = 0;
void setColor(int color) 
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}
void printColoredNumber(int num) 
{
    if(num == 0) 
    {
        setColor(8);  // خاکستری
        cout << "   -";
    }
    else if(num == 2) 
    { 
        setColor(15);  // سفید
        printf("%4d", num);
    }
    else if(num == 4) 
    { 
        setColor(14);  // زرد
        printf("%4d", num);
    }
    else if(num == 8) 
    { 
        setColor(12);  // قرمز
        printf("%4d", num);
    }
    else if(num == 16) 
    { 
        setColor(13);  // صورتی
        printf("%4d", num);
    }
    else if(num == 32) 
    { 
        setColor(9);   // آبی
        printf("%4d", num);
    }
    else if(num == 64) 
    { 
        setColor(10);  // سبز
        printf("%4d", num);
    }
    else if(num == 128) 
    { 
        setColor(11);  // فیروزه‌ای
        printf("%4d", num);
    }
    else if(num == 256) 
    { 
        setColor(5);   // بنفش
        printf("%4d", num);
    }
    else if(num == 512) 
    { 
        setColor(6);   // قهوه‌ای
        printf("%4d", num);
    }
    else if(num == 1024) 
    { 
        setColor(3);   // فیروزه‌ای پررنگ
        printf("%4d", num);
    }
    else 
    { 
        setColor(4);   // قرمز پررنگ
        printf("%4d", num);
    }
    setColor(7);  // برگشت به سفید
}
void show_board(vector<vector<int>>& board)
{
    system("cls");  // صفحه رو پاک کن
    setColor(9);
    cout << "=== 2048 GAME ===\n";
    setColor(11);
    printf("=== SCORE:% 10d\n", SCORE);
    setColor(7);

    for (int i = 0; i < Size; i++)
    {
        for (int j = 0; j < Size; j++)
        {
            printColoredNumber(board[i][j]);
        }
        cout << "\n";
    }

    // یه خط جداکننده
    setColor(8);
    cout << "\n********************\n";
    setColor(11);
    cout << "Enter W:UP / S:DOWN / D:RIGHT / A:LEFT / R:RESET / B:GO BACK / E:EXIT\n";
    setColor(7); 
}
void Wineffect()
{
    for(int flash = 0; flash < Size + 1; flash++)
    {
        system("cls");
        if(flash % 2 == 0)
        {
            setColor(12);
        }
        else
        {
            setColor(14);
        }
        cout <<"||       YOU WIN!         ||";
        for(int i = 0; i < 10; i++)
        {
            cout << "  *  ";
        }
        setColor(7);
        Sleep(300);
    }
}
void Gameovereffect()
{
    for(int flash = 0; flash < Size + 1; flash++)
    {
        system("cls");
        if(flash % 2 == 0)
        {
            setColor(8);
        }
        else
        {
            setColor(12);
        }
        cout <<"||       GAME OVER!         ||";
        for(int i = 0; i < 10; i++)
        {
            cout << "  ^^  ";
        }
        setColor(7);
        Sleep(300);
    }
}
bool CheckWin(vector<vector<int>>& board)
{
       for(int i = 0; i < Size; i++) 
       {
        for(int j = 0; j < Size; j++) 
        {
            if(board[i][j] == 2048) 
            {
                return true;
            }
        }
    }
    return false;
}
void initializeboard(vector<vector<int>>& board) // مقدار دهی
{
    board = vector<vector<int>>(Size, vector<int>(Size , 0)); // صفر کردن کاشی ها برای محاسبه راحت تر
    srand(time(0));
    int counter = 0;
    while (counter < 2) // کاشی های رندوم برای اول برنامه
    {
        int row = rand() % Size;
        int col = rand() % Size;
      if (board[row][col] == 0)
     {
        int value;
        if (rand() % 10 == 1)
        {
            value = 4;
        }
        else
        {
            value = 2;
        }
        board[row][col] = value;
        counter++;
      }
    }
}
bool moveTOleft(vector<vector<int>>& board) // حرکت به چپ(پایه ای برای حرکات بعدی)
{
    bool ISchanged = false;
    for(int i = 0; i < Size; i++) // بررسی سطر ها
    {
        vector<int> Save_row;
        int score = 0;
        for(int j = 0; j < Size; j++)
        {
            if(board[i][j] != 0)
            {
                Save_row.push_back(board[i][j]);
            }
        }
        for (int j = 0; j < (int)Save_row.size() - 1; j++)
        {
            if(Save_row[j] == Save_row[j + 1])
            {
                Save_row[j] *= 2;
                score += 2 * Save_row[j + 1];
                Save_row.erase(Save_row.begin() + j + 1); // پاک کردن عدد ادغام شده
                ISchanged = true;
            }
        }
        while(Save_row.size() < Size)
        {
            Save_row.push_back(0);
        }
        for(int j = 0; j < Size; j++)
        {
            if(board[i][j] != Save_row[j])
            {
                board[i][j] = Save_row[j];
                ISchanged = true;
            }
        }
        if(ISchanged)
        {
            SCORE += score;
        }
         
    } 
    return ISchanged;
}
void addRandom_Tile(vector<vector<int>>& board)//اضافه کردن کاشی تصادفی
{
    bool existsEmpty = false;
    for(int i = 0; i < Size; i++) 
    {
        for(int j = 0; j < Size; j++) 
        {
            if(board[i][j] == 0) 
            {
                existsEmpty = true;
                break;
            }
        }
        if(existsEmpty) break;
    }
    
    if(!existsEmpty) return;

    bool check = false;
    while (check == false)
    {
        int row = rand() % Size;
        int col = rand() % Size;
        if (board[row][col] == 0)
        {
            int value;
            if (rand() % 10 == 1)
            {
                check = true;
                value = 4;
            }
            else
            {
                check = true;
                value = 2;
            }
            board[row][col] = value;
        }
        else
        {
            check = false;
        }
    }
}
void rotate(vector<vector<int>>& board) //چرخش صفحه برای انجام سایر حرکات
{
    vector<vector<int>> temp(Size, vector<int>(Size));
    for (int i = 0; i < Size; i++)
    {
        for (int j = 0; j < Size; j++)
        {
            temp[j][Size - i - 1] = board[i][j];// منهای یک کردن به خاطر شروع از 0 
        }
    }
    board = temp;
}  
bool moveTOright(vector<vector<int>>& board)
{
    rotate(board);
    rotate(board);
    bool moved = moveTOleft(board);
    rotate(board);
    rotate(board);
    return moved;
}
bool moveDown(vector<vector<int>>& board)
{
    rotate(board);
    bool moved = moveTOleft(board);
    rotate(board);
    rotate(board);
    rotate(board);
    return moved;
}
bool moveUp(vector<vector<int>>& board)
{
    rotate(board);
    rotate(board);
    rotate(board);
    bool moved = moveTOleft(board);
    rotate(board);
    return moved;
}
bool gameover(vector<vector<int>>& board)
{
    for (int i = 0; i < Size; i++) //بررسی وجود خانه خالی
    {
        for (int j = 0; j < Size; j++)
        {
            if(board[i][j] == 0) 
            {
                return false;
            }
        }
    }
    for (int i = 0; i < Size; i++)
    {
        for (int j = 0; j < Size; j++)
        {
            if(j < Size - 1 && board[i][j] == board[i][j + 1])
            return false;
            if(i < Size - 1 && board[i][j] == board[i + 1][j])
            return false;
        }
    }
    return true;
}
void showLoadingScreen() 
{
    system("cls");   
    for(int i = 0; i <= 20; i++) {
        cout << "[";
        for(int j = 0; j < 20; j++) {
            if(j <= i) {
                setColor(10); 
                cout << "||";
                setColor(7);
            } else {
                cout << " ";
            }
        }
        cout << "] " << i*5 << "%\r";
        Sleep(50); //ایجاد تآخیر
    }
    cout << "\n\nReady! Press any key...";
    cin.get();
}
int main() //اصل برنامه
{
    char command;
/*     vector<vector<int>> test =
    {
        {2, 0, 0, 4},
        {4, 1024, 1024, 4},
        {0, 0, 8, 8},
        {2, 0, 2, 0}
    }; */
    vector<vector<int>> board;
    vector<vector<int>> lastmove;
   // board = test;
  initializeboard(board);
  showLoadingScreen();
  while(gamerunnig)
  {
    show_board(board);
    if(gameover(board))
    {
        Gameovereffect();
        return 0;
    }
    cin >> command;
    while(tolower(command) != 'b')
    {
        lastmove = board;
        break;
    }
    bool moved = false;
    switch (tolower(command))
    {
    case 'a':
        moved = moveTOleft(board);
        break;
    case 'd':
        moved = moveTOright(board);
        break;
    case 'w':
        moved = moveUp(board);
        break;
    case 's':
        moved = moveDown(board);
        break;
    case 'e':
        gamerunnig = false;
        setColor(12);
        cout << "You exited the game";
        setColor(8);
        break;
    case 'r':
        system("cls");
        initializeboard(board);
        show_board(board);
        break;
    case 'b':
        system("cls");
        show_board(lastmove);
        board = lastmove;
        break;
    default:
        setColor(12);
        cout << "invalid input";
        setColor(7);
        continue;
    }
    if(CheckWin(board))
 {
    Wineffect();
    cout << "\nContinue playing? (Y/N): ";
    char choice;
    cin >> choice;
    if(tolower(choice) == 'y') 
    {
        system("cls");
        initializeboard(board);
        show_board(board);
    }
    else
    {
        break;
    }
 }
    if(moved)
    {
        addRandom_Tile(board);
    }
  }  
    return 0;
} 