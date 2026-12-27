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
ll getinput(string s)
{
    while(true)
    {
        ll n = s.size();
        bool ok = (n < 18);
        for(int i = 0; i < n && ok; i++)
        {
            if(s[i] < 48 || s[i] > 57) ok = false;
        }
        if(ok) return stoll(s);
        cout << "Bro try to destroy my game but can't, hahahahaha noob. Choose another number pls\n";
        if(!(cin >> s)) return -1;
    }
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
    cout << "Game 1: Guessing number \n";
    cout << "In this game, you will try to guess the number from 1 to whatever number you choose\n";
    cout << "Max Verstappen will tell you if the number is higher or lower\n";
    cout << "but Max Verstappen may not love you so he can lie you at most 1 time per game\n";
    cout << "\n";
    cout << "Game 2: Text RPG \n";
    cout << "In this game, you will try fight again a bot. Each player have 15 HP. Whoever lose all their HP lose the game\n";
    cout << "You have 4 choices to do in each turn, Press key for each choices\n";
    cout << "[1]: Attack: Each successfully attack cause opponent 3 HP and can't spam attack 3 times in a row\n";
    cout << "[2]: Defend: Each successfully defend help block other player attack and cause them 1 HP and you can't defend 3 times in a row\n";
    cout << "[3]: Heal: Each successfully heal gain 4 HP but you can't heal if under attack\n";
}
void game1()
{
    printheader("GAME 1: GUESSING NUMBER");
    cout << "Choose the number range you want to guess\n";
    cout << "The range need to >= 10 and <= 1e17, enter 0 to return menu\n";
    string r;
    if(!(cin >> r)) return;
    ll range = getinput(r);
    if(range == -1) return;
    if(range == 0) return;
    while(range < 10)
    {
        cout << "The range too small, choose another range (or 0 to exit): ";
        if(!(cin >> r)) return;
        range = getinput(r);
        if(range == -1) return;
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
        string s;
        if(!(cin >> s)) return;
        ll guess = getinput(s);
        if(guess == -1) return;
        if(guess == 0)
        {
            cout << "\n You give up, hahahahaha noob! The secret number was: " << guess_num << "\n";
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
ll botrespondgame2()
{
    return rand()%3;
}
ll calc_delta(ll p, ll o)
{
    if(p == 1)
    {
        if(o == 1) return -3;
        if(o == 2) return -1;
        return 0;
    }
    if(p == 2) return 0;
    if(p == 3)
    {
        if(o == 1) return -3;
        return 4;
    }
    return 0;
}
void game2()
{
    ll your = 15, bot = 15;
    ll last_your = 0, streak_your = 0;
    ll last_bot = 0, streak_bot = 0;
    string move_name[] = {"", "Attack", "Defend", "Heal"};
    cout << "[1]: Attack\n";
    cout << "[2]: Defend\n";
    cout << "[3]: Heal\n";
    while(true)
    {
        printheader("GAME 2: TEXT RPG");
        cout << "[1]: Attack\n";
        cout << "[2]: Defend\n";
        cout << "[3]: Heal\n";
        cout << "Your HP: " << your << "\n";
        cout << "Bot HP: " << bot << "\n";
        cout << "Your choice: " << "(press 0 to comeback)" << "\n";
        string c;
        if(!(cin >> c)) return;
        ll choice = getinput(c);
        if(choice == -1) return;
        if(choice == 0) return;
        if(choice < 1 || choice > 3)
        {
            cout << "Invalid choice! Choose 1, 2, or 3.\n\n";
            continue;
        }
        if((choice == 1 || choice == 2) && choice == last_your && streak_your == 2)
        {
            cout << "You can't spam " << move_name[choice] << " 3 times in a row!\n\n";
            continue;
        }
        ll botchoice = botrespondgame2();
        botchoice++;
        while((botchoice == 1 || botchoice == 2) && botchoice == last_bot && streak_bot == 2)
        {
            botchoice = botrespondgame2() + 1;
        }
        streak_your = (choice == last_your) ? streak_your + 1 : 1;
        last_your = choice;
        streak_bot = (botchoice == last_bot) ? streak_bot + 1 : 1;
        last_bot = botchoice;
        cout << "You chose: " << move_name[choice] << " | Bot chose: " << move_name[botchoice] << "\n";
        your += calc_delta(choice, botchoice);
        bot += calc_delta(botchoice, choice);
        cout << "------------------------------------------------\n";
        if(your <= 0 && bot <= 0)
        {
            if(your < bot) cout << "Loser, try again buddy\n";
            else cout << "You defeat me..., congratulation. Will comeback soon with better version and defeat you!";
            pausescreen();
            break;
        }
        else if(your <= 0)
        {
            cout << "Loser, try again buddy\n";
            pausescreen();
            break;
        }
        else if(bot <= 0)
        {
            cout << "You defeat me..., congratulation. Will comeback soon with better version and defeat you!";
            pausescreen();
            break;
        }
        pausescreen();
        clearscreen();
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
        cout << "[2] Text RPG\n";
        cout << "[9] Quit\n\n";
        cout << "Your choice: ";
        string c;
        if(!(cin >> c)) return 0;
        ll choice = getinput(c);
        if(choice == -1) return 0;
        switch (choice)
        {
            case 0:
                tutorial();
                pausescreen();
                break;
            case 1:
                game1();
                break;
            case 2:
                game2();
                break;
            case 9:
                clearscreen();
                cout << "Goodbye! Thanks for playing.\n";
                return 0;
            default :
                cout << "Invalid choice! Please try again bro. \n";
                pausescreen();
                break;
        }
    }
}
