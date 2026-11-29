
#include <iostream>
#include<cstdlib>
using namespace std;
enum enQuestionLevel{easy=1,med=2,hard=3,mixLevel=4};
enum enOprationType{add=1,sub=2,mult=3,Div=4,mixop=5};


struct stQuetion 
{
    short Number1 = 0;
    short Number2 = 0;
    enQuestionLevel QuestionLevel;
    enOprationType oprationType;
    short CorrectAnswer = 0;
    short AnswerofUser = 0;
    bool ResultTureorFalse;



};


struct stQizz
{
    stQuetion QuestionList[100];
    short ManyofQuestion =0;
    enQuestionLevel QuestionLevel1;
    enOprationType opratoinType1;
    short NumberofRightAnswer = 0;
    short NumberofwrongAnswer = 0;
    bool IspassOrFail;



};

int Randowm(int from, int to) {

    return rand() % (to - from + 1) + from;
}
int ReadHowManyQuestion() {

    int NumberOfQeution = 0;
    do {
        cout << "How Many Questoins do you want to answer ? ";
        cin >> NumberOfQeution;

    } while (NumberOfQeution < 1 || NumberOfQeution>10);

    return NumberOfQeution;
}
enQuestionLevel ReadQuestionLevel() {

    int NumberofQuestionLevel1 ;
    do {
        cout << "Enter Question Level [1]easy,[2]med,[3]hard,[4]mix ? ";
        cin >> NumberofQuestionLevel1;

    } while (NumberofQuestionLevel1 < 1 || NumberofQuestionLevel1>4);

    return (enQuestionLevel)NumberofQuestionLevel1;
}
enOprationType ReadOPrationType() {

    int NumberofOprationType1 = 0;
    do {
        cout << "Enter Opration Type :[1]Add,[2]Sub,[3]Mult,[4]Div,[5]Mix ?";
        cin >> NumberofOprationType1;

    } while (NumberofOprationType1 < 1 || NumberofOprationType1>5);

    return (enOprationType)NumberofOprationType1;
}

enOprationType GetOprtionType() {

    return (enOprationType)Randowm(1 , 4);
}



short  calculte(short  Number1, short Number2, enOprationType oprationType) {


    switch (oprationType) {
        case enOprationType::add:
        return Number1 + Number2;
        case enOprationType::sub:
            return Number1 - Number2;
        case enOprationType::mult:
            return Number1 * Number2;
        case enOprationType::Div:
            return Number1 / Number2;
        default:
            return Number1 + Number2;



    }



}
stQuetion GeneratoneQuestion(enQuestionLevel QuestionLevel, enOprationType oprationType) {
    stQuetion Quetion;
    if (QuestionLevel == enQuestionLevel::mixLevel) {

        QuestionLevel = (enQuestionLevel)Randowm(1,3);
    }
    if (oprationType == enOprationType::mixop) {


        oprationType = GetOprtionType();
    }

    Quetion.oprationType = oprationType;
    Quetion.QuestionLevel = QuestionLevel;

    switch (QuestionLevel) {
    case enQuestionLevel::easy:
        Quetion.Number1 = Randowm(1, 10);
        Quetion.Number2= Randowm(1, 10);
        Quetion.CorrectAnswer = calculte(Quetion.Number1, Quetion.Number2, Quetion.oprationType);
        return Quetion;

    case enQuestionLevel::med:
        Quetion.Number1 = Randowm(10, 30);
        Quetion.Number2 = Randowm(10, 30);
        Quetion.CorrectAnswer = calculte(Quetion.Number1, Quetion.Number2, Quetion.oprationType);
        return Quetion;

    case enQuestionLevel::hard:
        Quetion.Number1 = Randowm(50, 100);
        Quetion.Number2 = Randowm(50, 100);
        Quetion.CorrectAnswer = calculte(Quetion.Number1, Quetion.Number2, Quetion.oprationType);
        return Quetion;

    }
    
    return Quetion;
}

char GetoprationType(enOprationType Opration) {

    
    switch (Opration) {

    case enOprationType::add:
        return '+';
    case enOprationType::sub:
        return '-';
    case enOprationType::mult:
        return '*';
    case enOprationType::Div:
        return '/';
    default:
        return '+';

    }


}

void printoneQuestion(stQizz Qizz, short NumberofQuestion) {
    
    cout << "Quesaton [" << NumberofQuestion + 1 << "/ " << Qizz.ManyofQuestion << "]" << endl;
    cout << Qizz.QuestionList[NumberofQuestion].Number1 << endl;
    cout << Qizz.QuestionList[NumberofQuestion].Number2;
    cout << GetoprationType(Qizz.QuestionList[NumberofQuestion].oprationType);
    cout <<endl<<"___________\n";



}
int enterofAnswerUser() {

    int Answerofuser;
    cin >> Answerofuser;
    return Answerofuser;
}

void checkAnswer(stQizz& Qizz, short NumberofQuestion) {

    if (Qizz.QuestionList[NumberofQuestion].AnswerofUser == Qizz.QuestionList[NumberofQuestion].CorrectAnswer) {

        Qizz.QuestionList[NumberofQuestion].ResultTureorFalse = true;
        Qizz.NumberofRightAnswer++;
        system("color 2F");
        cout << "Right Answer :-)" << endl;
    
    }
    else

    {
        Qizz.QuestionList[NumberofQuestion].ResultTureorFalse =false;
        Qizz.NumberofwrongAnswer++;
        system("color 4F");
        cout << "Wrong Answer :-(" << endl;
        cout << "The right answer is :" << Qizz.QuestionList[NumberofQuestion].CorrectAnswer << endl;
        cout << "\a";
    }

}
void  AskandcorrectAnswer(stQizz& Qizz) {

    for (short NumberofQuestion = 0; NumberofQuestion < Qizz.ManyofQuestion; NumberofQuestion++) {
        printoneQuestion( Qizz,NumberofQuestion);
        Qizz.QuestionList[NumberofQuestion].AnswerofUser= enterofAnswerUser();

        checkAnswer( Qizz,NumberofQuestion);


    }
    Qizz.IspassOrFail = (Qizz.NumberofRightAnswer >= Qizz.NumberofwrongAnswer);
}
void GeneratAllQuestion(stQizz &Qizz) {

    for (short NumberofQuestion = 0; NumberofQuestion < Qizz.ManyofQuestion; NumberofQuestion++) {



        Qizz.QuestionList[NumberofQuestion] = GeneratoneQuestion(Qizz.QuestionLevel1, Qizz.opratoinType1);
    }

}

string printPassorFail(bool passOrfail) {

    if (passOrfail)
    {
        system("color 2F");
        return "Pass";
    }
    else {
        system("color 4F");
        return "Fail";
    }
}

string Printnamelevel(enQuestionLevel Question) {

    string Q[4] = { "Easy","Med","Hard","Mix" };
    return Q[Question - 1];
}

string PrintnamOpration( enOprationType oprationType) {

    string op[5] = { "Add","Sub","Mult","Div","Mix"};
    return op[oprationType - 1];
}
void   printAllplayResultGame(stQizz Qizz) {
    cout << "_______________________________________________\n";

    cout << "Final Reuslt is " << printPassorFail(Qizz.IspassOrFail)<<endl;
    cout << "_______________________________________________\n";

    cout << "Number of Question : " << Qizz.ManyofQuestion << endl;
    cout << "Question level :" << Printnamelevel(Qizz.QuestionLevel1) << endl;
    cout << "Opration Type :" << PrintnamOpration( Qizz.opratoinType1) << endl;
    cout << "Number of Right Answer : " << Qizz.NumberofRightAnswer << endl;
    cout << "Number of wrong Answer :" << Qizz.NumberofwrongAnswer << endl;
    cout << "_______________________________________________\n";


}
void PlaymathGame() {
    stQizz Qizz;
    Qizz.ManyofQuestion = ReadHowManyQuestion();
    Qizz.QuestionLevel1= ReadQuestionLevel();
    Qizz.opratoinType1 = ReadOPrationType();

    
    GeneratAllQuestion(Qizz);
    AskandcorrectAnswer(Qizz);
    printAllplayResultGame(Qizz);
}

void restScreen() {

    system("cls");
    system("color 0F");
}

void startPlayGame() {


    char PlayAgain = 'Y';

    do {
        restScreen();
        PlaymathGame();
        cout << "Do You Went to play again ? Y/N? ";
        cin >> PlayAgain;

    } while (PlayAgain == 'Y' || PlayAgain == 'y');
   


}
int main()
{
    srand((unsigned)time(NULL));
    startPlayGame();
}


