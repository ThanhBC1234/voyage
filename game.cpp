#include<bits/stdc++.h>
using namespace std;
using ll = long long;
int main()
{
    srand(time(0));
    while(true)
    {
        cout << "Hi there, what game would you like to play?. Press the key number the game you want to play\n";
        cout << "T: Tutorial\n";
        cout << "1 Guessing number\n";
        char game; cin >> game;
        if(game == 'T')
        {
            cout << "Guessing number:\n In this game, you will try to guess the number from 1 to whatever number you choose.Max Verstappen will tell you if the number is higher or lower but Max Verstappen(the game master) may not love you so he can lie you. Maximum of lying time is 1\n";
        }
        else if(game == '1')
        {
            cout << "Choose the number range you want to guess\n";
            ll range; cin >> range;
            while(range < 10)
            {
                cout << "The range too small, choose another range\n";
                cin >> range;
            }
            ll k = 1+min(20LL,range);
            ll stack1 = 1+rand() % k;
            ll lie = 1 + rand() % stack1;
            cout << "You will guess the number between 1 and" << " " << range << "\n";
            ll guess_num = 1 + rand() % range;
            ll d = 0;
            while(true)
            {
                ll guess; cin >> guess;
                d++;
                bool flag = guess < guess_num;
                if(d == lie) flag = !flag;
                if(guess == guess_num)
                {
                    cout << "Correct, Congratulations!\n";
                    break;
                }
                else if(flag)
                {
                    cout << "The number is lower than Max Verstappen number\n";
                }
                else if(!flag)
                {
                    cout << "The number is higher than Max Verstappen number\n";
                }
            }
        }
    }

}
