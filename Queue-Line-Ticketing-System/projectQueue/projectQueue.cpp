
#include <iostream>
#include"ClsMyQueueline.h";
using namespace std;

int main()
{
	ClsQueueLine payBillsQueue("A0", 10);
	payBillsQueue.IssueTicket();
	payBillsQueue.IssueTicket();
	payBillsQueue.IssueTicket();
	payBillsQueue.IssueTicket();
	payBillsQueue.IssueTicket();
	payBillsQueue.IssueTicket();


	cout << "\nPay Bills Queue InFo : \n";
	payBillsQueue.PrintInfo();

	payBillsQueue.PrintTicketLineRTL();
	payBillsQueue.PrintTicketLineLTR();

	payBillsQueue.PrintAllTicket();


	payBillsQueue.ServerNextClient();
	cout << "\nPay Bills Queue After serving one client : \n";
	payBillsQueue.PrintInfo();

	system("pause>0");
}
