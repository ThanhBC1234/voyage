#include<bits/stdc++.h>
using namespace std;
using ll = long long;
void clearscreen()
{
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}
void pausescreen()
{
    cout << "\nPress Enter to go back...";
    cin.ignore(numeric_limits<streamsize>::max(),'\n');
    cin.get();
}
void printheader(const string& title)
{
    clearscreen();
    cout <<"================================================\n";
    cout << "    " << title << "\n";
    cout << "===============================================\n\n";
}
void tutorial()
{
    printheader("TUTORIAL");
    cout << "Guessing number: \n";
    cout << "In this game, you will try to guess the number from 1 to whatever number you choose\n";
    cout << "Max Verstappen will tell you if the number is higher or lower\n";
    cout << "but Max Verstappen may not love you so he can lie you at most 1 time per game\n";
}
void game1()
{
    printheader("GAME 1: GUESSING NUMBER");
    cout << "Choose the number range you want to guess\n";
    cout << "The range need to >= 10, enter 0 to return menu\n";
    ll range; cin >> range;
    if(range == 0) return;
    while(range < 10)
    {
        cout << "The range too small, choose another range (or 0 to exit): ";
        cin >> range;
        if(range == 0) return;
    }
    ll k = 1+min(20LL,range);
    ll stack1 = 1+rand() % k;
    ll lie = 1 + rand() % stack1;
    printheader("GAME 1: GUESSING NUMBER");
    cout << "You will guess the number between 1 and " << range << " (enter 0 to give up).\n\n";
    ll guess_num = 1 + rand() % range;
    ll d = 0;
    while(true)
    {
        cout << "Attempt #" << d + 1 << " - Enter your guess: ";
        ll guess; cin >> guess;
        if(guess == 0)
        {
            cout << "\n You gave up, hahahahaha noob! The secret number was: " << guess_num << "\n";
            pausescreen();
            return;
        }
        d++;
        bool flag = guess < guess_num;
        if(d == lie) flag = !flag;
        if(guess == guess_num)
        {
            cout << "Correct, Congratulations! You guessed it in " << d << " tries.\n";
            if(d >= lie) cout << "Max Verstappen lied u in attempt " << lie << "\n";
            else cout << "Max Verstappen didn't lie u \n";
            pausescreen();
            break;
        }
        else if(flag)
        {
            cout << "Your number is LOWER than Max Verstappen number\n";
        }
        else if(!flag)
        {
            cout << "Your number is HIGHER than Max Verstappen number\n";
        }
    }
}
int main()
{
    srand(time(0));
    while(true)
    {
        printheader("WELCOME TO GAME HUB!!!!!!");
        cout << "What would you like to play? Press the key:\n\n";
        cout << "[0] Tutorial\n";
        cout << "[1] Guessing Number\n";
        cout << "[9] Quit\n\n";
        cout << "Your choice: ";
        ll choice;
        cin >> choice;
        switch (choice){
            case 0:
                tutorial();
                pausescreen();
                break;
            case 1:
                game1();
                break;
            case 9:
                clearscreen();
                cout << "Goodbye! Thanks for playing.\n";
                break;
            default :
                cout << "Invalid choice! Please try again bro. \n";
                pausescreen();
                break;
        }
    }

}
