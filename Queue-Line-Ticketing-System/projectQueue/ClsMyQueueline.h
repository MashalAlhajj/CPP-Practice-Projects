#define _CRT_SECURE_NO_WARNINGS
#pragma once
#include<iostream>
#include<string>
#include<queue>
#include<ctime>
using namespace std;


class ClsQueueLine {
private:

	string _prefix;
	int _serverTime;
	int _WatingClient=0;
	int _TotalTicket=0;
	int _ServedClient=0;


public:
	ClsQueueLine(string per, int sarvertime) {

		_prefix = per;
		_serverTime = sarvertime;
	}


	class ClsTicket{

		string _DateTime;
		string _prefix;
		short _WatingClient;
		short _ServesTime;

	string _GetSystemDateTimeToString() {
		time_t t = time(0);
		tm now;
     localtime_s(&now,&t);

	short Day, Month, Year, Hour, Minute, Second;
	Day = now.tm_mday;
	Month = now.tm_mon + 1;
	Year = now.tm_year + 1900;
	Hour = now.tm_hour;
	Minute = now.tm_min;
	Second = now.tm_sec;
	return (to_string(Day) + "/" + to_string(Month) + "/" + to_string(Year) + "-"
		+ to_string(Hour) + ":" + to_string(Minute) + ":" + to_string(Second));
}



	public:

		ClsTicket(string prefix, short counter, short WaitClient, short ServeTime) {
			_prefix = prefix+to_string(counter);
			_DateTime = _GetSystemDateTimeToString();
			_WatingClient = WaitClient;
			_ServesTime = ServeTime;
		}


		string FullNumber() {

			return _prefix;
		}

		void Print() {


			cout << "\n\t\t\t\t__________________________________\n";
			cout << "\n\t\t\t\t " << _prefix;
			cout << "\n\t\t\t\t " << _DateTime;
			cout << "\n\t\t\t\t Wait Client " << _WatingClient;
			cout << "\n\t\t\t\t Server Time In ";
			cout << _ServesTime << " Mintues ";
			cout << "\n\t\t\t\t__________________________________\n";

		}

	};


	queue<ClsTicket>QueueLine;

	void IssueTicket() {
		_TotalTicket++;
		_WatingClient = QueueLine.size();
		QueueLine.push(ClsTicket(_prefix, _TotalTicket, _WatingClient, _serverTime* _WatingClient));
	}



	bool ServerNextClient() {

		if (QueueLine.empty()) {
			return false;
		}
		QueueLine.pop();
		_ServedClient++;
		return true;

	}


	void PrintAllTicket() {

		queue<ClsTicket>Qu = QueueLine;

		
		while (!Qu.empty()) {

			Qu.front().Print();
			Qu.pop();
		}


	}

	void PrintTicketLineRTL() {

		queue<ClsTicket>Qu = QueueLine;

		cout << "\t\t\t\tTicket : ";
		while (!Qu.empty()) {

			cout << "<--"<< Qu.front().FullNumber();
			Qu.pop();
		}

		cout << "\n";

	}

	void PrintTicketLineLTR() {

		queue<ClsTicket>Qu = QueueLine;
		string Line = "";
		cout << "\t\t\t\tTicket : ";
		while (!Qu.empty()) {

		Line="-->" +Qu.front().FullNumber()+Line;
			Qu.pop();
		}

		cout << Line;
		cout << "\n";

	}
	void PrintInfo() {

		cout << "\n\t\t\t\t_________________________________\n";
		cout << "\n\t\t\t\tQueue Info   ";
		cout << "\n\t\t\t\t_________________________________\n";
		cout << "\n\t\t\t\tPreFiex : " << _prefix;
		cout << "\n\t\t\t\tTotal Ticket :" << _TotalTicket;
		cout << "\n\t\t\t\tServerd Client :" << _ServedClient;
		cout << "\n\t\t\t\tWaiting Client :" << QueueLine.size();
		cout << "\n\t\t\t\t_________________________________\n";
	}
};