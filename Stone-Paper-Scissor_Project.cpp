// This is my first big project in C++ and hes about the Stone-Paper-Scissor Game.
#include <iostream>
#include <string>
#include <cstdlib>
#include <cmath>
#include "MyFirstLibrary.h"
using namespace std;
enum GameRequirements{Stone = 1, Paper = 2, Scissor = 3};
enum DeterminingWinneOfTheGame{Computer = 1, Player = 2, Draw = 3};

struct stRoundInfo
{
    int RoundNumber;
    GameRequirements PlayerChoice;
    GameRequirements ComputerChoice;
    DeterminingWinneOfTheGame Winner;
};
struct stGameResults
{
    int GameRounds;
    int PlayerWinCount;
    int ComputerWinCount;
    int DrawCount;
    DeterminingWinneOfTheGame GameWinner;
    string FinalWinnerName; 
};
GameRequirements ReadPlayerChoise(string Msg)
{
    int Choise;
    do
    {
        cout << Msg;
        cin >> Choise;
    } while (Choise < 1 || Choise > 3);
    return (GameRequirements)Choise;
}
DeterminingWinneOfTheGame WhoWonTheRound(GameRequirements UserChoise, GameRequirements ComputerChoise)
{
    if (UserChoise == ComputerChoise)
    {
        return DeterminingWinneOfTheGame::Draw;
    }
    else if ((
        UserChoise == GameRequirements::Stone && ComputerChoise == GameRequirements::Scissor) || 
        (UserChoise == GameRequirements::Paper && ComputerChoise == GameRequirements::Stone) ||
        (UserChoise == GameRequirements::Scissor && ComputerChoise == GameRequirements::Paper))
        {
            return DeterminingWinneOfTheGame::Player;
        }
    return DeterminingWinneOfTheGame::Computer;
       
}
string ConvertingChoiceToString(GameRequirements Choise)
{
    switch (Choise)
    {
    case GameRequirements::Stone:
        return "Stone";
    case GameRequirements::Scissor:
        return "Scissor";
    case GameRequirements::Paper:
        return "Paper";
    default:
        return "";
    }
}
string ConvertingWinnerToString(DeterminingWinneOfTheGame Winner)
{
    switch (Winner)
    {
    case DeterminingWinneOfTheGame::Player:
        return "Player";
    case DeterminingWinneOfTheGame::Computer:
        return "Computer";
    case DeterminingWinneOfTheGame::Draw:
        return "Draw";
    default:
        return "";
    }
}
void PrintRoundResults(stRoundInfo RoundInfo)
{
    if (RoundInfo.Winner == DeterminingWinneOfTheGame::Player)
    {
        system("color 20");
        cout << " \a"; 
    }
    else if (RoundInfo.Winner == DeterminingWinneOfTheGame::Computer)
    {
        system("color 4F");
    }
    else
    {
        system("color 6F");  
    }
    cout << "-----------------Round[" << RoundInfo.RoundNumber << "]Results-----------------" << endl;
    cout << "Player Choise is: " << ConvertingChoiceToString(RoundInfo.PlayerChoice) << endl;
    cout << "Computer Choise is: " << ConvertingChoiceToString(RoundInfo.ComputerChoice) << endl;
    cout << "Round winner is: " << ConvertingWinnerToString(RoundInfo.Winner) << endl; 
    cout << "---------------------------------------------------------------------------- \n";     
}
void ShowFinalGameResults(int PlayerWinCount, int ComputerWinCount, int DrawCount, int Rounds)
{
    cout << "\n\t'''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''\t\n";
    cout << "\t\t\t ++++ GAME OVER ++++ \t\n";
    cout << "\t'''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''\t\n";
    cout << "\t----------------- [ GAME RESULTS ] -----------------\t\n";
    cout << "Game Rounds: " << Rounds << endl;
    cout << "Computer won time: " << ComputerWinCount << endl;
    cout << "Player won time: " << PlayerWinCount << endl;
    cout << "Draw Time: " << DrawCount << endl;
    cout << "------------------------------------- \n";
    if (PlayerWinCount > ComputerWinCount)
    {
        cout << "The player is won.\t\n";
    }
    else if (ComputerWinCount > PlayerWinCount)
    {
       cout << "The Computer is won.\t\n";
    }
    else 
    {
        cout << "The Result is draw.\t\n";
    }
    cout << "\t'''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''\t\n";
}
void PlayGame()
{
    int Rounds = 0;
    int PlayerWinCount = 0, ComputerWinCount = 0, DrawCount = 0;
    do
    {
        Rounds = inputslibrary::ReadNumber("How many rounds do you want to play? \n");
        if (Rounds <= 0)
        {
            cout << "Invalid number please try again \n";
        }  
    } while (Rounds <= 0);
    stRoundInfo  RoundInfo;
    for (int X = 1; X <= Rounds; X++)
    {
        RoundInfo.RoundNumber = X;
        cout << "\n-------------------------------Round[" << X << "]-------------------------------\n";
        RoundInfo.PlayerChoice = ReadPlayerChoise("Your Choise: [1]Stone. [2]Paper. [3]Scissor. \n");
        RoundInfo.ComputerChoice = (GameRequirements) RandomLibrary::GetRandomNumbers(1, 3);  
        RoundInfo.Winner = WhoWonTheRound(RoundInfo.PlayerChoice, RoundInfo.ComputerChoice);
        if (RoundInfo.Winner == DeterminingWinneOfTheGame::Player)
        {
            PlayerWinCount++;
        }
        else if (RoundInfo.Winner == DeterminingWinneOfTheGame::Computer)
        {
            ComputerWinCount++;
        }
        else
        {
            DrawCount++;
        }
        PrintRoundResults(RoundInfo);
    }
    ShowFinalGameResults(PlayerWinCount, ComputerWinCount, DrawCount, Rounds);  
}
void StartGame()
{
    char PlayAgain = 'Y';
    do
    {
        ScreenLibrary::ResetScreen();
        PlayGame();
        cout << "Do you want to play again?.  Y/N \n";
        cin >> PlayAgain;

    } while (PlayAgain == 'Y' || PlayAgain == 'y');
    
}
int main()
{
    srand((unsigned)time(NULL));
    StartGame();
    return 0;
}