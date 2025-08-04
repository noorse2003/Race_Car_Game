/*Name: Amna Noor
Section: SE-F
Roll No: i22-1529*/
#include<iostream>
#include <algorithm>
#include <cstdlib> 
#include<Windows.h>
#include<fstream>
#include<time.h>
#include<string>
using namespace std;
int main();
int scores = 0;
int coins = 0;
int powers;
class Node
{
public:
	int data;
	int weight;
	char c;
	Node* next;
};
class List //List for each vertex's neighbous
{
public:
	Node* head;
	List()
	{
		head = nullptr;
	}
	bool IsEmpty()
	{
		if (head == NULL)
		{
			return true;
		}
		return false;
	}
	void insert(int n, int w, char ch) //will insert a new node in the list
	{
		Node* newNode = new Node();
		newNode->data = n;
		newNode->c = ch;
		newNode->weight = w;
		newNode->next = head;
		head = newNode;
	}
};
class Achievements
{
public:
	string type;
	char symbol;
	Achievements* next;
	Achievements()
	{
		type = "";
		symbol = '\0';
		next = nullptr;
	}
};
class linkedlist_achievements //list to keep track of achievements in the game
{
public:
	Achievements* head;
	linkedlist_achievements()
	{
		head = nullptr;
	}
	bool IsEmpty()
	{
		if (head == NULL)
		{
			return true;
		}
		return false;
	}
	void insert(string str, char sym)
	{
		Achievements* newNode = new Achievements();
		newNode->type = str;
		newNode->symbol = sym;
		newNode->next = head;
		head = newNode;
	}
};

template <typename T>//template type stack because it will be used once to push characters and once to push integer
class Stack
{
public:
	int top;
	T* arr;
	int capacity;
	Stack(int capacity) {
		this->capacity = capacity;
		arr = new T[capacity];
		top = -1;
	}
	bool IsEmpty() {
		return top == -1;
	}

	void push(T data) {
		arr[++top] = data;
	}
	T pop() {
		return arr[top--];
	}
	T peek() {
		return arr[top];
	}
};

class Queue { //Queue for elements/ characters in maze
private:
	struct Node {
		char data;
		Node* next;
		Node(char value) : data(value), next(nullptr) {}
	};

	Node* front;
	Node* rear;
	int queueSize;

public:
	Queue() : front(nullptr), rear(nullptr), queueSize(0) {}

	void enqueue(char element) {
		Node* newNode = new Node(element);
		if (isEmpty()) {
			front = rear = newNode;
		}
		else {
			rear->next = newNode;
			rear = newNode;
		}
		++queueSize;
	}

	char dequeue() {
		if (isEmpty()) {
			std::cerr << "Error: Queue is empty." << std::endl;
			return '\0'; // Assuming null character for an empty queue
		}

		Node* temp = front;
		char value = temp->data;

		front = front->next;
		delete temp;

		--queueSize;
		return value;
	}

	// Dequeue at an arbitrary index
	char dequeue_index(int index) { // to get character at certain index of queue
		if (index < 0 || index >= queueSize) {
			std::cerr << "Error: Invalid index." << std::endl;
			return '\0'; // Assuming null character for an invalid index
		}

		Node* current = front;
		Node* prev = nullptr;

		for (int i = 0; i < index; ++i) {
			prev = current;
			current = current->next;
		}

		char value = current->data;

		if (prev) {
			prev->next = current->next;
		}
		else {
			front = current->next;
		}

		if (!front) {
			rear = nullptr;
		}

		delete current;
		--queueSize;
		return value;
	}
	bool isEmpty() const {
		return front == nullptr;
	}

	int size() const {
		return queueSize;
	}
};
struct LeaderNode
{
public:
	int data;
	string name;
	LeaderNode* left;
	LeaderNode* right;
};
class Leadership //list to keep track of achievements in game
{
public:
	LeaderNode* root;
	int numitems;
	Leadership()
	{
		root = nullptr;
		numitems = 0;
	}
	void insert(int score, string n)
	{
		LeaderNode* newNode = new LeaderNode;
		newNode->data = score;
		newNode->name = n;
		newNode->left = nullptr;
		newNode->right = nullptr;
		if (root == nullptr)
		{
			root = newNode;
		}
		else
		{
			LeaderNode* curr = root;
			while (curr)
			{
				if (curr->data > score)
				{
					if (curr->left)
					{
						curr = curr->left;
					}
					else
					{
						curr->left = newNode;
						numitems++;
						break;
					}
				}
				else if (curr->data < score)
				{
					if (curr->right)
					{
						curr = curr->right;
					}
					else
					{
						curr->right = newNode;
						numitems++;
						break;
					}
				}
				else if (curr->data == score) //if scores of 2 users are equal
				{
					newNode->left = curr->right;
					curr->right = newNode;
					numitems++;
					break;
				}
			}
		}
	}
	void InOrder(LeaderNode* n)
	{
		if (n != nullptr)
		{
			InOrder(n->left);
			cout << "Player Name: " << n->name << "   " << "Scores: " << n->data << endl;
			InOrder(n->right);
		}
	}
	void display()
	{
		InOrder(root);
	}
};
class Graph //main class for handling all functions
{
public:
	int size;
	int vertices;
	List* arr;
	char** maze;
	int** graph;
	char** outputmaze;
	bool** is_visit = new bool* [size]; //to check if characters of maze($, *, #) are visited once then only change scores one time
	linkedlist_achievements la;
	Graph()
	{
		size = 0;
		vertices = 0;
		arr = nullptr;
		maze = nullptr;
		outputmaze = nullptr;
	}
	Graph(int size)  //initializing all variables
	{
		this->size = size;
		vertices = size * size;
		arr = new List[vertices];
		maze = new char* [size];
		outputmaze = new char* [size];
		for (int i = 0; i < size; i++)
		{
			maze[i] = new char[size];
			for (int j = 0; j < size; j++)
			{
				maze[i][j] = '-';
			}
		}
		for (int i = 0; i < size; i++)
		{
			outputmaze[i] = new char[size];
			for (int j = 0; j < size; j++)
			{
				outputmaze[i][j] = '-';
			}
		}
		graph = new int* [size];
		for (int i = 0; i < size; i++)
		{
			graph[i] = new int[size];
			for (int j = 0; j < size; j++)
			{
				graph[i][j] = 0;
			}
		}
		for (int i = 0; i < size; i++)
		{
			is_visit[i] = new bool[size];
			for (int j = 0; j < size; j++)
			{
				is_visit[i][j] = false;
			}
		}
	}
	void addEdge(int v1, int v2, int w, char c) // add edge between two node
	{
		arr[v1].insert(v2, w, c);
		arr[v2].insert(v1, w, c);
	}
	void addM(int v1, int v2, int w) // make adjacency matrix for edges
	{
		graph[v1][v2] = w;
		graph[v2][v1] = w;
	}
	void createGraph() //function to link nodes
	{
		int vertex = 0;
		for (int i = 0; i < size; i++)
		{
			for (int j = 0; j < size; j++)
			{
				if (j < size - 1) //if it's last column then don't add edge towards it's right
				{
					int ran_w = rand() % 16 + 5;  // Generates a random number between 5 and 20 
					addEdge(vertex, vertex + 1, ran_w, maze[i][j]);
					addM(i, j, ran_w);
				}
				if (i < size - 1) // if it is last row then don't add edge below it
				{
					int ran_w = rand() % 16 + 5;  // Generates a random number between 5 and 20 
					addEdge(vertex, vertex + size, ran_w, maze[i][j]);
					addM(i, j, ran_w);
				}
				vertex++;
			}
		}
	}


	void addElement(int row, int col, char element) { // add element at desired index of maze
		maze[row][col] = element;
	}
	void shuffleQueue(Queue& elementsQueue) { // to shift elements of queue at random positions in queue
		int size = elementsQueue.size();
		for (int i = size - 1; i > 0; --i) {
			int randomIndex = rand() % (i + 1); 	// to g enerate a random index between 0 and i 

			char temp = elementsQueue.dequeue_index(randomIndex); // Swap the current element with the randomly chosen element
			elementsQueue.enqueue(temp);
		}
	}
	void Maze(int coins, int powers, int obs, int walls, int start, int end)
	{
		srand(time(0));
		Queue q;
		// Enqueue power-ups
		for (int i = 0; i < powers; ++i) {
			q.enqueue('*');

		}
		// Enqueue walls
		for (int i = 0; i < walls; ++i) {
			q.enqueue('|');

		}
		// Enqueue coins
		for (int i = 0; i < coins; ++i) {
			q.enqueue('$');
		}
		// Enqueue obstacles
		for (int i = 0; i < obs; ++i) {
			q.enqueue('#');
		}

		// Shuffle the queue to ensure random placement
		shuffleQueue(q);
		for (int i = 1; i < size - 1; ++i) {
			for (int j = 1; j < size - 1; ++j) {
				if (maze[i][j] == '-' && !q.isEmpty()) {
					char element = q.dequeue();
					addElement(i, j, element);
					std::random_shuffle(&maze[0], &maze[size - 1]); // shuffling elements of array to ensure rondomness
				}
			}
		}

		// there should be at least one path from starting vertex to end vertex 
		addElement(start, 0, 'S');
		addElement(end, size - 1, 'E');
	}
	void displayMaze(int m) {
		int powers, coins, obstacles, walls;
		//depending on mode calculate number of walls, obstacles, coins, powers
		if (m == 1)
		{     //hard mode 
			powers = size - 3;
			coins = size - 3;
			obstacles = size - 2;
			walls = size - 2;
		}
		else if (m == 2)
		{
			//medium mode
			powers = size - 3;
			coins = size - 2;
			obstacles = size - 3;
			walls = size - 2;
		}
		else
		{
			//easy mode
			powers = size - 2;
			coins = size - 2;
			obstacles = size - 3;
			walls = size - 3;
		}
		Maze(coins, powers, obstacles, walls, 0, size - 1); //function calling for enqueue and dequeue
		for (int i = 0; i < size; ++i) {
			for (int j = 0; j < size; ++j) {
				cout << maze[i][j] << ' '; //display maze at last
			}
			cout << endl;
		}
		for (int i = 0; i < size; i++)
		{
			for (int j = 0; j < size; j++)
			{
				outputmaze[i][j] = maze[i][j]; //this maze will be used in automatic mode so that original maze 
				//is always as it was created first time
			}
		}
	}
	int mindistance(int distance[], bool visit[]) //function to get minimum distance node in array of distances
	{
		int minDist = INT_MAX;
		int minIndex = -1;
		for (int i = 0; i < vertices; i++)
		{
			if (!visit[i] && distance[i] < minDist)
			{
				minDist = distance[i];
				minIndex = i; //will return nth vertex which has minimum distance in distance array
			}
		}
		return minIndex;
	}
	void Dijkstra(int source) // function to calculate the shortest path from staring node to all nodes
	{
		int* parent = new int[vertices]; //to keep track of parents
		int* Dist = new int[vertices]; // to keep track of updated distances
		bool* visited = new bool[vertices]; //to keep track of visited nodes
		for (int i = 0; i < vertices; i++)
		{
			visited[i] = false;
		}
		for (int i = 0; i < vertices; i++)
		{
			parent[i] = -1;
		}
		for (int i = 0; i < vertices; i++)
		{
			Dist[i] = INT_MAX; //initialization to infinity
		}
		Dist[source] = 0;
		int counter = 0, i = 0;
		while (counter != vertices - 1)
		{                                 //this counter will run till last vertex
			i = mindistance(Dist, visited);
			visited[i] = true;
			for (Node* temp = arr[i].head; temp != nullptr; temp = temp->next)
			{
				int v = temp->data;
				int weight = temp->weight;
				if (!visited[v] && Dist[i] != INT_MAX && Dist[i] + weight < Dist[v])
				{

					Dist[v] = Dist[i] + weight;
					parent[v] = i;  //
				}
			}
			counter++;
		}

		printShortestPath(0, vertices - 1, parent);
		delete[] parent;
		delete[] Dist;
		delete[] visited;
	}
	void printShortestPath(int source, int destination, int* parent) {   //function to print path
		Stack<int> st(vertices);                                  //this path print shortest distaned vertices from
		int currentNode = destination;                         //start to end only no other vertices
		HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
		// Trace back the path and push nodes onto the stack
		while (currentNode != -1) {
			st.push(currentNode);  //Parents from end node to start node will be in stack
			currentNode = parent[currentNode];
		}
		std::cout << "Shortest Path from start to end avoiding '#' and '|': ";
		while (!st.IsEmpty()) {
			int node = st.peek();
			st.pop(); //poping parents
			if (arr[node].head->c == '#' || arr[node].head->c == '|') {
				std::cout << " Taking Alternative ";
				continue;
			}

			outputmaze[node / size][node % size] = 'P';
			std::cout << "Node " << node << " Symbol: " << arr[node].head->c << " -> " << endl;
		}

		std::cout << "End" << std::endl;
		for (int i = 0; i < size; ++i) {
			for (int j = 0; j < size; ++j) {
				if (outputmaze[i][j] == 'P')
				{

					cout << SetConsoleTextAttribute(hConsole, FOREGROUND_RED) << ' ';
					//	cout << outputmaze[i][j] << ' ';
					SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
				}

				else
				{
					cout << outputmaze[i][j] << ' ';
				}
			}
			cout << std::endl;
		}

	}
	struct Coordinates // x,y position
	{
		int x;
		int y;
		Coordinates(int i, int j)
		{
			this->x = i;
			this->y = j;
		}
	};
	void Play()
	{    //for manual
		
		Coordinates c(0, 0);
		
		Game(c);
		
	}
	void Game(Coordinates c)   //Actual working function in manual case
	{
		string name;
		cout << "Enter your Name: " << endl;
		cin.ignore();
		std::getline(cin, name);
		ofstream fout("Scores.txt", ios::app);  //file handling
		if (!fout.is_open())
		{
			cout << "Unable to open the file" << endl;
		}
		fout << "\n" << "Player Name: " << name << endl;
		cout << "Start Playing:" << endl;
		char ch;
		int distance_travelled = 0;
		while (true)
		{
			clock_t start = clock();
			cin >> ch;
			clock_t end = clock();
			int new_coordinate_x = c.x; //maintaining ith element of maze
			int new_coordinate_y = c.y; //maintaining jth element of maze
			if (ch == 'W' || ch == 'w') //up
			{
				if (new_coordinate_x < size - 1)
				{
					--new_coordinate_x;  //ith element will decrease when user will go 'up'. Row will decrease
					distance_travelled++;
				}
				else
				{
					cout << "You are going out game's boundary." << endl;
				}
			}
			else if (ch == 'S' || ch == 's') //down
			{
				if (new_coordinate_x < size - 1)
				{
					++new_coordinate_x;  //ith element will increase when user will go 'down'. Row will increase
					distance_travelled++;
				}
				else
				{
					cout << "You are going out game's boundary." << endl;
				}
			}
			else if (ch == 'A' || ch == 'a') //left
			{
				if (new_coordinate_y > 0)
				{
					--new_coordinate_y;  //jth element will decrease when user will go 'left'. Column will decrease
					distance_travelled++;
				}
				else
				{
					cout << "You are going out game's boundary." << endl;
				}
			}
			else if (ch == 'D' || ch == 'd')
			{
				if (new_coordinate_y < size - 1)
				{
					++new_coordinate_y;  //jth element will increase when user will go 'right'. Column will increase
					distance_travelled++;
				}
				else
				{
					cout << "You are going out game's boundary." << endl;
				}
			}
			else if (ch == 'q' || ch == 'Q')
			{
				exit(0);
			}
			else
			{
				cout << "Invalid Move" << endl;
				break;
			}
			Coordinates new_coordinate(new_coordinate_x, new_coordinate_y);
			c = new_coordinate; //updating new coordinate;
			if (c.x == size - 1 && c.y == size - 1)
			{
				cout << "Game ended. Your scores: " << scores << endl;
				fout << "Score: " << scores << endl;
				break;
			}
			if (end >= 0 && distance_travelled > 1)
			{
				scores++;
			}
			system("cls");
			Display(c);
		}

		display_achievement();
		fout.close();
	}
	void display_achievement() //will display linked list having achievements in game
	{
		cout << "Here are your achievements for this Game:" << endl;
		Achievements* current = la.head;
		if (current)
		{

			while (current->next)
			{
				cout << current->type << " : " << current->symbol << endl;
				current = current->next;
			}
		}
	}
	void Display(Coordinates c)
	{
		for (int i = 0; i < size; i++)
		{
			for (int j = 0; j < size; j++)
			{
				if (i == c.x && j == c.y)
				{
					cout << 'C'; //show car at updated position
					//is_visit[i][j] = true;

					if (maze[i][j] == '|') //if user hits the wall. Game will over. Program will terminate
					{
						cout << setw(120) << "Game Over! You touched the Wall." << endl;
						cout << "Press key to again start game" << endl;
						scores = 0;
						return;
					}
					else if (maze[i][j] == '#') //if there's obstacle then score will decreased by 2
					{
						//if (!is_visit[i][j]) {
							if (scores > 0 && scores >> 1 && scores >> 2)
								scores = scores - 2;
						//}
					}
					else if (maze[i][j] == '*') //if there's power then score will increased by 2
					{
						//if (!is_visit[i][j])
						//{
							scores = scores + 2;
							la.insert("Powers", '*'); //push in linked list
							powers++;
						//}
					}
					else if (maze[i][j] == '$') //if there's coin, push it in linked list
					{
						//if (!is_visit[i][j])
						//{
							la.insert("Coins", '$');
							coins++;
						//}
					}
					else if (maze[i][j] == 'E') //If there is end node then game is finished.
					{
						cout << "Game Finished! You won. Your Scores: " << scores << endl;
						exit(0);
					}
				}
				else
				{
					cout << maze[i][j] << ' ';
				}
			}
			cout << endl;
		}
		cout << "Scores: " << scores << endl;
	}
	~Graph()
	{
		delete[]arr;
		arr = nullptr;
		for (int i = 0; i < size; ++i) {
			delete[] maze[i];
		}
		delete[] maze;
		for (int i = 0; i < size; ++i) {
			delete[] outputmaze[i];
		}
		delete[] outputmaze;
		for (int i = 0; i < size; ++i) {
			delete[] graph[i];
		}
		delete[] graph;
	}
};