#include<iostream>
#include<string>
#include<fstream>
#include<stdlib.h>
#include <conio.h>

using namespace std;

fstream registerfile, team1, team2, team3, tempTeamFile, tempFile;
string fname, lname, dob, t1, line, output, line1, output2;
int registerno, score, teamOp, registerNo;


void registerPlayer();
void displayPlayers();
void searchPlayer();
void selectPlayer();
void addTeam();
void displayTeam();
void deletePlayerFromTeams(int deleteRegNo);
void deletePlayer();
void adminFunction();
void aboutUs();
void contactUs();

int main() {
	int op1 = 10;
	string username, password;
	cout << "\t\t\t\t.................................................." << endl
		<< "\t\t\t\t     Welcome To The Upcountry Warriors Club!!" << endl
		<< "\t\t\t\t.................................................." << endl << endl;
	do {
		cout << "1. User Login!!" << endl
			<< "2. About Us!!" << endl
			<< "3. Contact Us!!" << endl
			<< "4. Exit!!" << endl << endl
			<< "Select Option: ";
		cin >> op1;

		system("cls");

		switch (op1) {
		case 1:
			cout << "Enter Username : ";
			cin >> username;
			cout << "Enter Password : ";
			cin >> password;
			cout << endl << endl;

			if (username == "admin" && password == "admin123") {
				adminFunction();
			}
			else {
				cout << "Invalid username or password!" << endl;
			}
			break;
		case 2:
			aboutUs();
			break;
		case 3:
			contactUs();
			break;
		case 4:
			cout << "Exiting the program. Goodbye!" << endl;
			break;
		default:
			cout << "Please Enter Valid Number" << endl << endl;
			break;
		}

	} while (op1 != 4);

	return 0;
}

void registerPlayer() {

	string registerPlayer;

	cout << endl << endl << "Player First Name : ";
	cin >> fname;
	cout << "Player Last Name : ";
	cin >> lname;
	cout << "Player's Date of Birth (YYYY-MM-DD) : ";
	cin >> dob;
	cout << "Player's Runs That Scored : ";
	cin >> score;
	cout << "Player's Registration Number (ex: 123)  : ";
	cin >> registerno;


	registerfile.open("Register.txt", ios::app);

	if (registerfile.is_open()) {

		registerfile << registerno << "\t\t" << fname << " " << lname << "\t\t\t" << dob << "\t\t\t" << score << endl;

		cout << endl << "\t\t....................................." << endl << "\t\t   Player Registered Successfully!!" << endl << "\t\t....................................." << endl << endl;

	}
	else {

		cout << "The File Not Open!!" << endl;
	}
	registerfile.close();
} //this is the player registration function.

void displayPlayers() {
	string registeredPlayer;
	registerfile.open("Register.txt", ios::in);

	while (getline(registerfile, registeredPlayer)) {
		cout << registeredPlayer << endl;
	}
	registerfile.close();

	cout << endl << endl;
}

void searchPlayer() {
	int searchRegNo;
	cout << "Enter the Registration Number to search: ";
	cin >> searchRegNo;

	registerfile.open("Register.txt", ios::in);
	if (!registerfile.is_open()) {
		cout << "The File Not Open!!" << endl;
		return;
	}

	bool found = false;
	while (getline(registerfile, line)) {
		if (line.find(to_string(searchRegNo)) != string::npos) {
			cout << "Player Found: " << line << endl;
			found = true;
		}
	}

	if (!found) {
		cout << "Player with Registration Number " << searchRegNo << " not found." << endl;
	}

	registerfile.close();
}

void selectPlayer() {
	int selectRegNo;
	cout << "Enter the Registration Number to search: ";
	cin >> selectRegNo;

	registerfile.open("Register.txt", ios::in);
	if (!registerfile.is_open()) {
		cout << "The File Not Open!!" << endl;
		return;
	}

	bool found = false;
	while (getline(registerfile, line)) {
		if (line.find(to_string(selectRegNo)) != string::npos) {
			output = line;
			found = true;
		}
	}

	if (!found) {
		cout << "Player with Registration Number " << selectRegNo << " not found." << endl;
	}

	else {
		cout << endl;
	}

	registerfile.close();
}

void addTeam() {
	cout << "1. Team 1" << endl << "2. Team 2" << endl << "3. Team 3" << endl << endl;
	cout << "Enter the team number do you want to add : ";
	cin >> teamOp;

	team1.open("team1.txt", ios::app);
	team2.open("team2.txt", ios::app);
	team3.open("team3.txt", ios::app);
	switch (teamOp) {
	case 1:
		if (team1.is_open()) {
			selectPlayer();
			team1 << output << endl;

			cout << "Player Added Team 1 Successfully!!" << endl << endl;
		}
		else {
			cout << "The File Not Open!!" << endl;
		}
		break;
	case 2:
		if (team2.is_open()) {
			selectPlayer();
			team2 << output << endl;

			cout << "Player Added Team 2 Successfully!!" << endl << endl;
		}
		else {
			cout << "The File Not Open!!" << endl;
		}
		break;
	case 3:
		if (team3.is_open()) {
			selectPlayer();
			team3 << output << endl;

			cout << "Player Added Team 3 Successfully!!" << endl << endl;
		}
		else {
			cout << "The File Not Open!!" << endl;
		}
		break;
	}
	team1.close();
	team2.close();
	team3.close();
}

void displayTeam() {
	int displayOp;
	cout << "1. Team 1" << endl << "2. Team 2" << endl << "3. Team 3" << endl << endl;
	cout << "Enter the team number do you want to display : ";
	cin >> displayOp;

	switch (displayOp) {
	case 1:
		team1.open("team1.txt", ios::in);
		cout << "\t\t\tTeam 1" << endl;
		while (getline(team1, line1)) {

			cout << line1 << endl;
		}
		team1.close();
		cout << endl << endl;
		break;

	case 2:
		team2.open("team2.txt", ios::in);
		cout << "\t\t\tTeam 2" << endl;
		while (getline(team2, line1)) {

			cout << line1 << endl;
		}
		team2.close();
		cout << endl << endl;
		break;
	case 3:
		team3.open("team3.txt", ios::in);
		cout << endl << "\t\t\tTeam 3" << endl;
		while (getline(team3, line1)) {

			cout << line1 << endl;
		}
		team3.close();
		cout << endl << endl;
		break;
	default:
		cout << "Insert Valid Option!!";
		break;
	}
}

void deletePlayerFromTeams(int deleteRegNo) {
	for (int i = 1; i <= 3; i++) {
		string teamFileName = "team" + to_string(i) + ".txt";
		fstream teamFile;
		teamFile.open(teamFileName, ios::in);
		tempTeamFile.open("tempTeam.txt", ios::out);

		if (!teamFile.is_open() || !tempTeamFile.is_open()) {
			cout << "The File Not Open!!" << endl;
			return;
		}

		bool found = false;
		while (getline(teamFile, line)) {
			if (line.find(to_string(deleteRegNo)) != string::npos) {
				found = true;
				cout << "Player with Registration Number " << deleteRegNo << " deleted from " << teamFileName << "." << endl;
			}
			else {
				tempTeamFile << line << endl;
			}
		}

		teamFile.close();
		tempTeamFile.close();

		remove(teamFileName.c_str());
		rename("tempTeam.txt", teamFileName.c_str());
	}
}

void deletePlayer() {
	int deleteRegNo;
	cout << "Enter the Registration Number to delete: ";
	cin >> deleteRegNo;

	cout << "......................................................................................." << endl;

	registerfile.open("Register.txt", ios::in);
	tempFile.open("temp.txt", ios::out);

	if (!registerfile.is_open() || !tempFile.is_open()) {
		cout << "The File Not Open!!" << endl;
		return;
	}

	bool found = false;
	while (getline(registerfile, line)) {
		if (line.find(to_string(deleteRegNo)) != string::npos) {
			found = true;
			cout << "Player with Registration Number " << deleteRegNo << " deleted from Register." << endl;
		}
		else {
			tempFile << line << endl;
		}
	}

	registerfile.close();
	tempFile.close();

	if (!found) {
		cout << "Player with Registration Number " << deleteRegNo << " not found." << endl;
		return;
	}

	remove("Register.txt");
	rename("temp.txt", "Register.txt");

	deletePlayerFromTeams(deleteRegNo);
}

void adminFunction() {
	int op2, op3;

	system("cls");

	do {
		cout << "1. Display Players Information" << endl
			<< "2. Add New Players" << endl
			<< "3. Manage Teams" << endl
			<< "4. Search Players" << endl
			<< "5. Logout" << endl
			<< "Select Option : ";
		cin >> op2;

		system("cls");

		switch (op2) {
		case 1:
			cout << endl << endl << "\t\t..................Player Information.................." << endl << endl;
			cout << "Register ID\t\tName\t\t\tDate Of Birth\t\t\tScore" << endl << endl;
			displayPlayers();
			cout << "....................................................." << endl << endl;
			break;
		case 2:
			registerPlayer();
			break;
		case 3:
			do {
				cout << "1. Add Players to Team!!" << endl
					<< "2. View Teams!!" << endl
					<< "3. Delete Player!!" << endl
					<< "4. Back!!" << endl
					<< "Select Option: ";
				cin >> op3;

				switch (op3) {
				case 1:
					addTeam();
					break;
				case 2:
					displayTeam();
					break;
				case 3:
					deletePlayer();
					cout << "......................................................................................." << endl << endl << endl;
					break;
				case 4:
					cout << endl;
					break;
				default:
					cout << "Enter Valid Option!!" << endl << endl;
					break;
				}
			} while (op3 != 4);
			break;
		case 4:
			searchPlayer();
			break;
		case 5:
			cout << "Log out Successfully!!" << endl << endl;
			break;
		default:
			cout << "Please enter valid number" << endl << endl << endl;
			break;
		}

	} while (op2 != 5);
}

void aboutUs() {
	cout << "\t\t\t\t.................................................." << endl
		<< "\t\t\t\t     The Upcountry Warriors Club!!" << endl
		<< "\t\t\t\t.................................................." << endl << endl;
	cout << "Upcountry Warriors is a highly esteemed baseball club in the city," << endl << "recognized for its outstanding performance and strong community presence." << endl << "Our club is dedicated to nurturing local talent, promoting sportsmanship," << endl << "and fostering a love for baseball among players of all ages. With a rich history of achievements and a vibrant fan base, the Upcountry Warriors continue to inspire and engage the community" << endl << "through competitive games and events." << endl << endl;
}

void contactUs() {
	cout << "Office Address: Upcountry Warriors Baseball Club" << endl << "1234 Home Run Avenue" << endl << "City, State, ZIP Code" << endl << "Phone: (123) 456-7890" << endl << "Email: info@upcountrywarriors.com" << endl << endl;
}

 