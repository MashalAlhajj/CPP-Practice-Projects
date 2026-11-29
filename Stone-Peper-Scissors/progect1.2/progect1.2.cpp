
#include <iostream>
#include<string>
#include<cstdalign>
#include<time.h>
using namespace std;

enum  enchoiceGame{stone=1,paper=2,scissor=3};
enum enWhowinner{user=1,computer=2,noWinner=3};

struct stResultInfo
{
    short NumberofRounds = 0;
    short NumberofUser = 0;
    short Numberofcomputer = 0;
    short NumberofDramtime = 0;
    enWhowinner WhoWinner;
    string nameWinner = "";

};
struct stRoundInfo
{
    short NumberofRound=0;
    enchoiceGame userchoice;
    enchoiceGame computerchoice;
    enWhowinner whoWinner;
    string nameWhoWinner = "";
};
int ReadNumberOfRounds() {
    int NumberofRounds;
    do {
        cout << "How Many Rounds 1 to 10 ? " << endl;
        cin >> NumberofRounds;
    } while (NumberofRounds < 1 || NumberofRounds>10);

    return NumberofRounds;

}

int Randowm(int from, int to) {
    return rand() % (to - from + 1) + from;
}

enchoiceGame ReadOfuser() {
    int Numberofuser;
    do {
        cout << "Your choice: [1]:stone, [2]:paper, [3]:scissor ? ";
        cin >> Numberofuser;
    } while (Numberofuser < 1 || Numberofuser>3);
    return (enchoiceGame)Numberofuser;
}

enchoiceGame GetOFcomputer() {

    return (enchoiceGame)Randowm(1,3);
}

enWhowinner WhoWinnerofGame(stRoundInfo winner) {

    if (winner.userchoice == winner.computerchoice) {
        return enWhowinner::noWinner;
    }
    switch (winner.userchoice)
    {
    case enchoiceGame::paper:
        if (winner.computerchoice == enchoiceGame::scissor)
            return enWhowinner::computer;
        break;
    case enchoiceGame::scissor:
        if (winner.computerchoice == enchoiceGame::stone)
            return enWhowinner::computer;
        break;
    case enchoiceGame::stone:
        if (winner.computerchoice == enchoiceGame::paper)
            return enWhowinner::computer;
    }
    return enWhowinner::user;

}

string Winnerofname(enWhowinner winner) {

    string whoWinner[3] = { "user","computer","no winner" };
    return whoWinner[winner - 1];
}
string choiceofGame(enchoiceGame choice) {

    string whochoice[3] = { "stone","paper","scissor" };
    return whochoice[choice - 1];
}
void PrintOfcolor(enWhowinner winner) {

    switch (winner)
    {
    case enWhowinner::user:
        system("color 2F");
        break;
    case enWhowinner::computer:
        system("color 4F");
        cout << "\a";
        break;
    case enWhowinner::noWinner:
        system("color 6F");

    }


}
void PrintOfoneRounds(stRoundInfo Roundinfo) {

    cout << "_____________________Rounds [" << Roundinfo.NumberofRound << "]_____________\n";
    cout << "Player1 choices :" << choiceofGame(Roundinfo.userchoice)  << endl;
    cout << "Computer choice : " << choiceofGame(Roundinfo.computerchoice) << endl;
    cout << "Rounds winner : [" << Roundinfo.nameWhoWinner<<"]" << endl;
    cout << "____________________________________________\n";

    PrintOfcolor(Roundinfo.whoWinner);

}

string tab(short number) {
    string t = "";
    for (int i = 1; i <= number; i++) {
        t = t + "\t";
        cout << t;
    }
    return t;
}
void PrintHedar() {
    cout << tab(1) << "__________________________________________________________________\n" << endl;
    cout << tab(1) << "                 +++ G a m e  O v e r +++                       " << endl;
    cout << tab(1) << "__________________________________________________________________" << endl << endl;
}

enWhowinner winnerofreult(short numberofuser, short numberofcomputer) {

    if (numberofuser > numberofcomputer) {
        return enWhowinner::user;
    }
    else if (numberofcomputer > numberofuser) {
        return enWhowinner::computer;
    }
    else
    {
        return enWhowinner::noWinner;
    }
}

stResultInfo ResultInfo(int NumberofRounds,short Numberofuser,short Numberofcomputer,short Numberofdrawtime) {
    stResultInfo Result;
    Result.NumberofRounds = NumberofRounds;
    Result.NumberofUser = Numberofuser;
    Result.Numberofcomputer = Numberofcomputer;
    Result.NumberofDramtime = Numberofdrawtime;
    Result.WhoWinner = winnerofreult(Numberofuser, Numberofcomputer);
    Result.nameWinner = Winnerofname(Result.WhoWinner);


    return Result;
  
}

void PrintAllRounds(stResultInfo Result) {

    cout << tab(1)<<"_____________________________[Game Results]________________________\n";
    cout << tab(1) <<"Game Rounds      :" << Result.NumberofRounds << endl;
    cout << tab(1) <<"User won time    :" << Result.NumberofUser << endl;
    cout << tab(1) <<"Computer won time:" << Result.Numberofcomputer << endl;
    cout << tab(1) <<"Draw times       :" << Result.NumberofDramtime << endl;
    cout << tab(1) <<"Final winner     :" << Result.nameWinner << endl;
    cout << tab(1) <<"___________________________________________________________________\n";

}

stResultInfo StartGame(int HowManyOFRounds) {
    stRoundInfo RoundInfo;
  
    short NumberofUser = 0, Numberofcomputer = 0, NumberofDramtime = 0;
    for (int startGame = 1; startGame <= HowManyOFRounds; startGame++) {

        cout << "Rounds [" << startGame << "] begins :" << endl;
        RoundInfo.NumberofRound = startGame;
        RoundInfo.userchoice = ReadOfuser();
        RoundInfo.computerchoice = GetOFcomputer();
        RoundInfo.whoWinner = WhoWinnerofGame(RoundInfo);
        RoundInfo.nameWhoWinner = Winnerofname(RoundInfo.whoWinner);


        PrintOfoneRounds(RoundInfo);
        if (RoundInfo.whoWinner == enWhowinner::computer) 
            Numberofcomputer++;
        
        else if (RoundInfo.whoWinner == enWhowinner::user) 
            NumberofUser++;
        
        else
        
            NumberofDramtime++;
        

    }
   
    
   

  return  ResultInfo(HowManyOFRounds, NumberofUser, Numberofcomputer, NumberofDramtime);
   
}


void resetScreen() {

    system("cls");
    system("color 0F");

}

void PlayGame() {

    char enter = 'Y';
    do {
        resetScreen();
      stResultInfo Result = StartGame(ReadNumberOfRounds());
      PrintHedar();
      PrintAllRounds(Result);

      cout << tab(1)<<"Do you want to play again ? Y/N ?";
      cin >> enter;



    } while (enter == 'Y' || enter == 'y');


}




int main()
{
    srand((unsigned)time(NULL));
    PlayGame();
}


