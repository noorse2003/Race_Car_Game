/*Name: Amna Noor
Section: SE-F
Roll No: i22-1529*/
#include<iostream>
#include <cstdlib> 
#include<iomanip>
#include <stdlib.h>
#include <conio.h> 
#include<Windows.h>
#include<fstream>
#include"i221529_F.h"
#include<time.h>
#include<string>
#include<sstream>
using namespace std;
void Leadership_board()
{
	ifstream fs;
	string line;
	Leadership board;
	fs.open("Scores.txt");
	if (!fs.is_open())
	{
		cout << "Unable to open the file" << endl;
	}
	else
	{
		while (std::getline(fs, line))
		{
			if (line.find("Player Name:") != std::string::npos)
			{
				string player = line.substr(line.find(":") + 1);
				string next;
				if (std::getline(fs, next))
				{
					if (next.find("Score:") != std::string::npos)
					{
						std::stringstream ss(next.substr(next.find(':') + 1));
						int score;
						ss >> score;
						board.insert(score, player);
					}
				}

			}

		}
		board.display();
	}
}
int main()
{
	int choice, mode, size, so;
	cout << setw(100) << "Read This Before Starting Game!" << endl;
	cout << "For Automatic Mode, I will show you path by my-self. You will only watch me playing the game and enjoy." << endl;
	cout << "For Manual Mode, You have to press following keys else, you will be out of game world." << endl;
	cout<<setw(60) << "-->Press W: UP" << endl;
	cout << setw(60) << "-->Press S: DOWN" << endl;
	cout << setw(60) << "-->Press A: LEFT" << endl;
	cout << setw(60) << "-->Press D: RIGHT" << endl;
	cout << "Games rules are simple as follow: " << endl;
	cout << setw(50) << "-> If you touched the boundary wall: '|' you will be out to game's world." << endl;
	cout << setw(50) << "-> If you got the power: '*' your scores will increase by 3/2." << endl;
	cout << setw(50) << "-> If you got the coin: '$' your money will increase" << endl;
	cout << setw(50) << "-> If you touched the obstacle: '#' your scores will decrease by 1/2." << endl;
	cout << "At end of game, your achievements will be shown to you." << endl;
	while (true)
	{
		cout << setw(100) << "=================================================" << std::endl;
		cout << setw(100) << "|          WELCOME TO THE GAME   WORLD          |" << std::endl;
		cout << setw(100) << "=================================================" << std::endl;
		cout << "Enter the Size of Maze according to your choice:";
		cin >> size;
		Graph graph(size);
		cout << setw(80) << "1. Leadership Board" << std::endl;
		cout << setw(80) << "2. Automatic Mode" << std::endl;
		cout << setw(80) << "3. Manual Mode" << std::endl;
		cout << setw(75) << "4. Quit" << std::endl;

		cin >> choice;
		switch (choice)
		{
		case 1:
			Leadership_board();
			break;
		case 2:
			system("cls");
			for (int i = 0; i < 10; i++)
				cout << endl;
			cout << setw(100) << "==================================================" << std::endl;
			cout << setw(100) << "|          WELCOME TO THE AUTOMATIC MODE          |" << std::endl;
			cout << setw(100) << "==================================================" << std::endl;
			graph.displayMaze(2);
			graph.createGraph();
			graph.Dijkstra(0);
			break;
		case 3:
			system("cls");
			for (int i = 0; i < 10; i++)
				cout << endl;
			cout << setw(100) << "==================================================" << std::endl;
			cout << setw(100) << "|          WELCOME TO THE MANUAL MODE             |" << std::endl;
			cout << setw(100) << "==================================================" << std::endl;
			cout << setw(80) << "1. Hard Mode" << std::endl;
			cout << setw(80) << "2. Medium Mode" << std::endl;
			cout << setw(80) << "3. Easy Mode" << std::endl;
			cin >> mode;
			if (mode > 3 || mode < 1)
			{
				cout << "Wrong Input." << endl;
				return 0;
			}
			system("cls");
			srand(static_cast<unsigned>(time(0))); //for random characters in maze 
			graph.displayMaze(mode);
			graph.createGraph();
			graph.Play();
			break;
		case 4:
			system("cls");
			for (int i = 0; i < 10; i++)
				cout << endl;
			cout << setw(100) << "======================" << std::endl;
			cout << setw(100) << "|        Exited      |" << std::endl;
			cout << setw(100) << "======================" << std::endl;
			break;
		default:
			system("cls");
			for (int i = 0; i < 10; i++)
				cout << endl;
			cout << setw(100) << "==============================" << std::endl;
			cout << setw(100) << "|         Wrong Input        |" << std::endl;
			cout << setw(100) << "==============================" << std::endl;
			break;
		}
	}
	return 0;

}